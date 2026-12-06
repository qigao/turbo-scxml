"""Validate immutable CI release bundles and publish them with explicit approval.

The producer is a successful Native SDK CI push on main; its exact commit,
attempt, archive digest and dependency lock are checked again before publication.
This module never rebuilds an SDK or runs an installed-consumer build.
"""
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tarfile
from urllib.parse import urlencode
import zipfile


def require(condition, message):
    if not condition:
        raise ValueError(message)


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def gh_json(*args, payload=None):
    command = ["gh", "api", *args]
    if payload is not None:
        command += ["--input", "-"]
    return json.loads(subprocess.check_output(
        command, input=None if payload is None else json.dumps(payload).encode("utf-8")
    ))


def profiles(lock):
    return sorted(name for name in lock["profiles"] if not name.endswith("-tsan"))


def version_valid(version):
    require(re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", version), "Expected X.Y.Z version")


def producer(repository, source, run_id, attempt):
    require(re.fullmatch(r"[0-9a-f]{40}", source), "Invalid producer source SHA")
    require(run_id > 0 and attempt > 0, "Invalid run or attempt")
    return {"repository": repository, "source": source,
            "run_id": run_id, "run_attempt": attempt}


def asset_names(lock, version):
    return [f"turbo-scxml-{version}-{profile}.tar" for profile in profiles(lock)]


def verify(directory, lock_path, version, expected):
    """Validate the full aggregate bundle, including provenance inside each tar."""
    version_valid(version)
    lock_bytes = lock_path.read_bytes()
    lock = json.loads(lock_bytes)
    lock_digest = hashlib.sha256(lock_bytes).hexdigest()
    manifest = read_json(directory / "release-manifest.json")
    require(manifest["schema"] == 1 and manifest["version"] == version,
            "Wrong release schema/version")
    require(manifest["producer"] == expected, "Wrong producer")
    require(manifest["sdk_lock_sha256"] == lock_digest and
            manifest["cache"] == lock["cache"], "Wrong dependency lock")
    rows = manifest["assets"]
    names = asset_names(lock, version)
    require([row["profile"] for row in rows] == profiles(lock),
            "Missing, duplicate or unexpected platform profile")
    require({path.name for path in directory.glob("*.tar")} == set(names),
            "Unexpected archive set")
    sums = []
    for row, name in zip(rows, names, strict=True):
        profile = row["profile"]
        locked = lock["profiles"][profile]
        archive = directory / name
        metadata = {
            "schema": 1,
            "version": version,
            "profile": profile,
            "triplet": locked["triplet"],
            "qualification": "cross-build" if profile.startswith("android-") else "native-slate-test",
            "producer": expected,
            "sdk_lock_sha256": lock_digest,
            "cache": lock["cache"],
            "dependencies": {
                package["repo"]: {
                    "version": package["version"],
                    "asset": locked["assets"][package["repo"]]["name"],
                    "sha256": locked["assets"][package["repo"]]["sha256"],
                } for package in lock["packages"]
            },
        }
        actual = {**metadata, "asset": name, "size": archive.stat().st_size,
                  "sha256": digest(archive)}
        require(row == actual, f"{profile}: metadata, size or archive hash mismatch")
        with tarfile.open(archive, "r:") as tar:
            require(json.load(tar.extractfile("BUILD-MANIFEST.json")) == metadata,
                    f"{profile}: embedded provenance mismatch")
            require(tar.extractfile("sdk-lock.json").read() == lock_bytes,
                    f"{profile}: embedded dependency lock mismatch")
            members = set(tar.getnames())
            require({"LICENSE", "NOTICE", "THIRD_PARTY_NOTICES.md",
                     "include/scxml/scxml.h", "include/scxml/component.h",
                     "include/scxml/chttp_event_io.h", "include/ccxml/ccxml.h",
                     "include/voicexml/voicexml.h"} <= members,
                    f"{profile}: missing public SDK files")
            for target in ("turbo_scxml", "turbo_ccxml", "turbo_scxml_component",
                           "turbo_voicexml", "turbo_voicexml_cmeta", "turbo_scxml_cnet_event_io",
                           "turbo_scxml_chttp_event_io", "turbo_ccxml_quickjs", "turbo_voicexml_quickjs"):
                metadata_path = f"share/slate/{target}/pkg.json"
                require(metadata_path in members, f"{profile}: missing {metadata_path}")
                pkg = json.load(tar.extractfile(metadata_path))
                require(pkg["name"] == target and pkg["version"] == version,
                        f"{profile}: incorrect Slate export for {target}")
        sums.append(f"{row['sha256']}  {name}\n")
        print(f"{profile}: verified {row['sha256']} ({row['size']} bytes)")
    require((directory / "SHA256SUMS").read_text(encoding="utf-8") == "".join(sums),
            "SHA256SUMS differs from the verified manifest")
    return [directory / name for name in names + ["release-manifest.json", "SHA256SUMS"]]


def prepare(stage, version, run_id):
    """Resolve the original successful main run, then verify its exact artifact."""
    version_valid(version)
    repository = os.environ["GITHUB_REPOSITORY"]
    run = gh_json(f"repos/{repository}/actions/runs/{run_id}")
    require(run["id"] == run_id and run["repository"]["full_name"] == repository and
            run["head_repository"]["full_name"] == repository and run["head_branch"] == "main" and
            run["path"] == ".github/workflows/native-sdk-ci.yml" and run["event"] == "push" and
            run["status"] == "completed" and run["conclusion"] == "success",
            "Producer must be a successful Native SDK CI push on main")
    source = run["head_sha"]
    attempt = run["run_attempt"]
    expected = producer(repository, source, run_id, attempt)
    subprocess.run(["git", "merge-base", "--is-ancestor", source, "HEAD"], check=True)
    project = json.loads(subprocess.check_output(["git", "show", f"{source}:slate.json"]))
    require(project["version"] == version, "Source version does not match")
    stage.mkdir(parents=True, exist_ok=False)
    lock = stage / "sdk-lock.json"
    lock.write_bytes(subprocess.check_output(["git", "show", f"{source}:ci/sdk-lock.json"]))
    artifact_name = f"turbo-scxml-release-bundle-{source}-{attempt}"
    pages = gh_json("--paginate", "--slurp",
                    f"repos/{repository}/actions/runs/{run_id}/artifacts?per_page=100")
    matches = [a for page in pages for a in page["artifacts"] if a["name"] == artifact_name]
    require(len(matches) == 1 and not matches[0]["expired"], "Missing or expired release bundle")
    artifact = matches[0]
    require(artifact["workflow_run"]["id"] == run_id and
            artifact["workflow_run"]["head_sha"] == source, "Artifact producer mismatch")
    archive = stage / "producer.zip"
    subprocess.run(["curl", "--fail", "--location", "--silent", "--show-error",
                    "--header", f"Authorization: Bearer {os.environ['GH_TOKEN']}",
                    "--header", "Accept: application/vnd.github+json",
                    "--output", str(archive),
                    f"https://api.github.com/repos/{repository}/actions/artifacts/{artifact['id']}/zip"],
                   check=True)
    require(archive.stat().st_size == artifact["size_in_bytes"] and
            artifact["digest"] == "sha256:" + digest(archive), "Artifact ZIP digest or size mismatch")
    directory = stage / "bundle"
    directory.mkdir()
    allowed = set(asset_names(read_json(lock), version) + ["release-manifest.json", "SHA256SUMS"])
    with zipfile.ZipFile(archive) as bundle:
        require(len(bundle.namelist()) == len(allowed) and set(bundle.namelist()) == allowed,
                "Unexpected bundle files")
        for name in sorted(allowed):
            (directory / name).write_bytes(bundle.read(name))
    verify(directory, lock, version, expected)
    (stage / "producer.json").write_text(json.dumps(expected) + "\n", encoding="utf-8")
    print(f"Qualified producer: {source}, run {run_id}, attempt {attempt}")


def publish(stage, version):
    """Upload to a new draft, check every server-side digest, then publish."""
    repository = os.environ["GITHUB_REPOSITORY"]
    expected = read_json(stage / "producer.json")
    require(expected["repository"] == repository, "Wrong repository")
    assets = verify(stage / "bundle", stage / "sdk-lock.json", version, expected)
    tag = "v" + version
    source = expected["source"]
    subprocess.run(["git", "merge-base", "--is-ancestor", source, "HEAD"], check=True)
    existing = subprocess.run(["git", "show-ref", "--verify", "--quiet", f"refs/tags/{tag}"])
    require(existing.returncode == 1, f"Ref {tag} already exists or cannot be checked")
    notes = (
        f"TurboSCXML {version}: static SDKs for the seven qualified platform profiles.\n\n"
        "SCXML/CCXML/VoiceXML, CHttp App, CNet and ACE ServiceHost use the released split SDK family. "
        "Native executable tests and the required Linux ASan+UBSan gate passed. "
        "Android is cross-build only; this is not a claim of complete W3C conformance.\n\n"
        "Each archive includes its matching sdk-lock.json and BUILD-MANIFEST.json. "
        "Use SHA256SUMS to verify the downloaded SDKs. External SDKs are not bundled.\n\n"
        f"Source: {source}\n"
        f"Producer: https://github.com/{repository}/actions/runs/{expected['run_id']} "
        f"(attempt {expected['run_attempt']})\n"
    )
    release = gh_json("--method", "POST", f"repos/{repository}/releases", payload={
        "tag_name": tag, "target_commitish": source, "name": f"TurboSCXML {version}",
        "body": notes, "draft": True, "prerelease": False,
    })
    release_id = release["id"]
    require(release["draft"] and release["tag_name"] == tag and
            release["target_commitish"] == source, "Unexpected draft release")
    uploaded = []
    for path in assets:
        result = subprocess.check_output([
            "curl", "--fail", "--silent", "--show-error", "--request", "POST",
            "--header", f"Authorization: Bearer {os.environ['GH_TOKEN']}",
            "--header", "Content-Type: application/octet-stream",
            "--data-binary", "@" + str(path),
            f"https://uploads.github.com/repos/{repository}/releases/{release_id}/assets?"
            + urlencode({"name": path.name}),
        ])
        asset = json.loads(result)
        require(asset["state"] == "uploaded" and asset["name"] == path.name and
                asset["size"] == path.stat().st_size and asset["digest"] == "sha256:" + digest(path),
                f"Uploaded asset does not match: {path.name}")
        uploaded.append(asset["id"])
    remote = gh_json(f"repos/{repository}/releases/{release_id}/assets?per_page=100")
    require({a["id"] for a in remote} == set(uploaded), "Unexpected uploaded asset set")
    # Create exactly the qualified source tag. Ref creation fails if it exists;
    # do not overwrite an existing tag or publish a draft with the wrong target.
    ref = gh_json("--method", "POST", f"repos/{repository}/git/refs",
                  payload={"ref": f"refs/tags/{tag}", "sha": source})
    require(ref["object"]["sha"] == source, "Tag source mismatch")
    result = gh_json("--method", "PATCH", f"repos/{repository}/releases/{release_id}",
                     payload={"draft": False})
    require(not result["draft"] and result["tag_name"] == tag, "Release was not published")
    print(result["html_url"])


if __name__ == "__main__":
    action, *args = sys.argv[1:]
    if action == "verify":
        directory, lock, version = args
        verify(Path(directory), Path(lock), version,
               producer(os.environ["GITHUB_REPOSITORY"], os.environ["GITHUB_SHA"],
                        int(os.environ["GITHUB_RUN_ID"]), int(os.environ["GITHUB_RUN_ATTEMPT"])))
    elif action == "prepare":
        stage, version, run_id = args
        prepare(Path(stage), version, int(run_id))
    elif action == "publish":
        stage, version = args
        publish(Path(stage), version)
    else:
        raise ValueError(f"Unknown action: {action}")

"""Create and assemble native SDK release artifacts from the qualified CI graph.

Only the seven non-sanitized profiles are distributed. The aggregate bundle is
built after every native and sanitizer gate passes. No consumer build is run.
"""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import shutil
import sys
import tarfile

ROOT = Path.cwd()
LOCK_PATH = ROOT / "ci/sdk-lock.json"
LOCK = json.loads(LOCK_PATH.read_text(encoding="utf-8"))
PROFILES = LOCK["profiles"]


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def write_json(path, value):
    path.write_text(json.dumps(value, indent=2, sort_keys=True) + "\n", encoding="utf-8")


def producer():
    return {
        "repository": os.environ["GITHUB_REPOSITORY"],
        "source": os.environ["GITHUB_SHA"],
        "run_id": int(os.environ["GITHUB_RUN_ID"]),
        "run_attempt": int(os.environ["GITHUB_RUN_ATTEMPT"]),
    }


def package(sdk, output, profile):
    selected = PROFILES[profile]
    version = json.loads((ROOT / "slate.json").read_text(encoding="utf-8"))["version"]
    if profile.startswith("android-"):
        readelf = Path(os.environ["ANDROID_NDK_TOOLCHAIN_DIR"]) / "bin/llvm-readelf"
        for library in sdk.rglob("*.so"):
            headers = subprocess.check_output([readelf, "-lW", library], text=True)
            loads = [int(line.split()[-1], 16) for line in headers.splitlines()
                     if line.lstrip().startswith("LOAD ")]
            if not loads or min(loads) < 16384:
                raise ValueError(f"{library}: ELF LOAD alignment below 16 KiB")
    for name in ("LICENSE", "NOTICE", "THIRD_PARTY_NOTICES.md"):
        shutil.copyfile(ROOT / name, sdk / name)
    shutil.copyfile(LOCK_PATH, sdk / "sdk-lock.json")
    metadata = {
        "schema": 1,
        "version": version,
        "profile": profile,
        "triplet": selected["triplet"],
        "qualification": "cross-build" if profile.startswith("android-") else "native-slate-test",
        "producer": producer(),
        "sdk_lock_sha256": digest(LOCK_PATH),
        "cache": LOCK["cache"],
        "dependencies": {
            row["repo"]: {
                "version": row["version"],
                "asset": selected["assets"][row["repo"]]["name"],
                "sha256": selected["assets"][row["repo"]]["sha256"],
            } for row in LOCK["packages"]
        },
    }
    write_json(sdk / "BUILD-MANIFEST.json", metadata)
    output.mkdir(parents=True, exist_ok=True)
    asset = output / f"turbo-scxml-{version}-{profile}.tar"
    with tarfile.open(asset, "w", format=tarfile.PAX_FORMAT) as archive:
        for entry in sorted(sdk.iterdir()):
            archive.add(entry, arcname=entry.name)
    write_json(output / f"{profile}.json", {
        **metadata, "asset": asset.name, "size": asset.stat().st_size,
        "sha256": digest(asset),
    })


def assemble(output):
    rows = []
    current = producer()
    lock_digest = digest(LOCK_PATH)
    for profile in sorted(PROFILES):
        row = json.loads((output / f"{profile}.json").read_text(encoding="utf-8"))
        if row["profile"] != profile or row["producer"] != current or row["sdk_lock_sha256"] != lock_digest:
            raise ValueError(f"{profile}: wrong producer or dependency lock")
        expected = f"turbo-scxml-{row['version']}-{profile}.tar"
        if row["asset"] != expected:
            raise ValueError(f"{profile}: wrong asset name")
        asset = output / expected
        if row["size"] != asset.stat().st_size or row["sha256"] != digest(asset):
            raise ValueError(f"{profile}: corrupt archive")
        rows.append(row)
    versions = {row["version"] for row in rows}
    if len(versions) != 1:
        raise ValueError("Mixed SDK versions")
    if {p.name for p in output.glob("*.tar")} != {row["asset"] for row in rows}:
        raise ValueError("Unexpected SDK archive set")
    write_json(output / "release-manifest.json", {
        "schema": 1, "version": versions.pop(), "producer": current,
        "sdk_lock_sha256": lock_digest, "cache": LOCK["cache"], "assets": rows,
    })
    (output / "SHA256SUMS").write_text(
        "".join(f"{row['sha256']}  {row['asset']}\n" for row in rows), encoding="utf-8")


if __name__ == "__main__":
    action, *args = sys.argv[1:]
    if action == "package":
        sdk, output, profile = args
        package(Path(sdk), Path(output), profile)
    elif action == "assemble":
        output, = args
        assemble(Path(output))
    else:
        raise ValueError(f"Unknown action: {action}")

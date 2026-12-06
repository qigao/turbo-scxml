"""Check the installed VoiceXML packages using the project's own Slate targets."""

import json
from pathlib import Path
import subprocess
import sys
import tempfile


def check(root, preset, stage, name, expected_headers):
    package = Path("share/slate") / name / "pkg.json"
    subprocess.run([
        "slate", "install", "--root", str(root), "--preset", preset, "--target", name,
        "--build-dir", str(stage / "build"), "--components", "runtime,dev",
        "--prefix", str(stage / "sdk"),
    ], check=True)
    prefix = stage / "sdk"
    metadata = prefix / package
    sdk = json.loads(metadata.read_text())
    headers = {p.name for p in (prefix / "include/voicexml").glob("*.h")}
    if headers != expected_headers:
        raise ValueError(f"{name} installed unexpected headers: {headers}")
    if (prefix / "include/scxml").exists() or (prefix / "include/ccxml").exists():
        raise ValueError(f"{name} installed unrelated TurboSCXML headers")
    public = {"xml_parser"}
    private = set()
    if name == "turbo_voicexml_cmeta":
        public.add("cmeta_cmeta")
        private.update(("data_bind", "query_vm"))
    if (set(sdk["public"]["deps"]) != public
            or set(sdk.get("private", {}).get("deps", [])) != private
            or set(sdk["dependencyVersions"]) != public | private):
        raise ValueError(f"{name} exported incorrect upstream package dependencies")
    libs = sdk["public"]["libs"]
    forbidden = ("turbo_scxml.", "turbo_ccxml", "cflow", "cserde", "cbind", "chttp", "quickjs", "qjs")
    for item in libs:
        if any(word in Path(item).name.lower() for word in forbidden):
            raise ValueError(f"{name} unexpectedly links {item}")
    for item in [*libs, *sdk["public"]["includeDirs"], *sdk["runtimeBins"]]:
        if "/" in item:
            resolved = (metadata.parent / item).resolve(strict=True)
            resolved.relative_to(prefix.resolve())
    if not any(name in Path(lib).name for lib in libs):
        raise ValueError(f"{name} archive missing from its own link interface")


def check_disabled_profile(root, stage, compiler):
    prefix = stage / "sdk"
    subprocess.run([
        "slate", "install", "--root", str(root), "--preset", "base", "--compiler", compiler,
        "--build-dir", str(stage / "build"), "--components", "dev", "--prefix", str(prefix),
    ], check=True)
    optional = (prefix / "include/voicexml/cmeta.h", prefix / "share/slate/turbo_voicexml_cmeta")
    if any(path.exists() for path in optional):
        raise ValueError("The base preset installed the optional VoiceXML CMeta profile")
    if not (prefix / "share/slate/turbo_voicexml/pkg.json").is_file():
        raise ValueError("The base preset is missing the VoiceXML package")


if __name__ == "__main__":
    root, build = map(Path, sys.argv[1:3])
    preset = sys.argv[3]
    with tempfile.TemporaryDirectory(dir=build) as tmp:
        base_headers = {"voicexml.h", "resource.h", "data_resource.h"}
        check(root, preset, Path(tmp) / "base", "turbo_voicexml", base_headers)
        check(root, preset, Path(tmp) / "cmeta", "turbo_voicexml_cmeta", base_headers | {"cmeta.h"})
        check_disabled_profile(root, Path(tmp) / "disabled", "msvc" if preset == "release-msvc" else "llvm-mingw")

"""Check both first-run packages against the lip catalog and each other."""
import hashlib
import json
from pathlib import Path
import tomllib
import zipfile


def verify():
    package = tomllib.loads(Path("lip.toml").read_text(encoding="utf-8"))
    version = package["version"]
    assert package["id"] == "github.com/rometet/Altematica"
    root = Path("dist") / f"v{version}"
    info = json.loads((root / "Altematica-BUILD_INFO.json").read_bytes())
    defaults = json.loads(Path("config.default.json").read_bytes())
    baseline = None
    for variant, suffix, language in [("", "en", "en_US"), ("jp", "jp", "ja_JP")]:
        spec, = package["variants"][variant]
        assert spec["side"] == "client" and spec["platform"] == "win-x64"
        asset, = spec["assets"]
        name = f"Altematica-client-windows-x64-{suffix}.zip"
        assert asset["urls"] == ["https://{{id}}/releases/download/v{{version}}/" + name]
        assert asset["place"] == [{"src": "Altematica/", "dest": "mods/Altematica/"}]
        path = root / name
        digest = hashlib.sha256(path.read_bytes()).hexdigest().upper()
        assert digest == info["client_sha256"][suffix]
        with zipfile.ZipFile(path) as archive:
            files = {k: archive.read(k) for k in archive.namelist()}
            assert len(files) == len(archive.namelist())
        assert all(k.startswith("Altematica/") and ".." not in k for k in files)
        assert "Altematica/config/config.json" not in files
        settings = json.loads(files.pop("Altematica/config.default.json"))
        assert settings == {**defaults, "language": language}
        manifest = json.loads(files["Altematica/manifest.json"])
        assert manifest["name"] == "Altematica" and manifest["version"] == version
        assert manifest["entry"] == "Altematica.dll" and manifest["platform"] == "client"
        assert [k for k in files if k.lower().endswith(".dll")] == ["Altematica/Altematica.dll"]
        dll = files["Altematica/Altematica.dll"]
        assert dll[:2] == b"MZ" and hashlib.sha256(dll).hexdigest().upper() == info["dll_sha256"]
        assert files["Altematica/LICENSE"] and files["Altematica/THIRD_PARTY_NOTICES.md"]
        if baseline is not None:
            assert baseline == files, "Unexpected differences between language packages"
        baseline = files
        print(name, language, digest)

    upgrade = root / "Altematica-client-windows-x64-upgrade.zip"
    digest = hashlib.sha256(upgrade.read_bytes()).hexdigest().upper()
    assert digest == info["client_sha256"]["upgrade"]
    with zipfile.ZipFile(upgrade) as archive:
        assert all(k.startswith("AltematicaUpgrade/") for k in archive.namelist())
        files = {k.replace("AltematicaUpgrade/", "Altematica/", 1): archive.read(k) for k in archive.namelist()}
        assert len(files) == len(archive.namelist())
    assert json.loads(files.pop("Altematica/config.default.json")) == {**defaults, "language": "ja_JP"}
    manifest = json.loads(files.pop("Altematica/manifest.json"))
    assert manifest == {**json.loads(baseline.pop("Altematica/manifest.json")), "name": "AltematicaUpgrade"}
    assert files == baseline
    print(upgrade.name, digest)


if __name__ == "__main__":
    verify()

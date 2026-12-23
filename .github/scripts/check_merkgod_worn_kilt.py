#!/usr/bin/env python3
"""Fail unless MerkGod worn kilt meshes and model.cfg match the worn-mesh rules."""

from __future__ import annotations

import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MALE_P3D = ROOT / "MerkGod" / "data" / "Skirt_Kilt_M.p3d"
FEMALE_P3D = ROOT / "MerkGod" / "data" / "Skirt_Kilt_F.p3d"
MODEL_CFG = ROOT / "MerkGod" / "data" / "model.cfg"

CLOTH_TEX = r"MerkGod\data\Kilt_Texture.paa"
CLOTH_MAT = r"dz\characters\pants\data\skirt.rvmat"
SKIN_TEX = r"#(argb,8,8,3)color(0.843,0.769,0.659,1.000,co)"
SKIN_MAT = r"dz\characters\heads\data\hhl_dummy_skin_material.rvmat"

VIEW_PILOT = 1100.0
GEOMETRY_MIN = 1.0e12


class CheckError(Exception):
    pass


def read_asciiz(data: bytes, offset: int) -> tuple[str, int]:
    end = data.index(b"\x00", offset)
    return data[offset:end].decode("latin1"), end + 1


def parse_mlod(path: Path) -> list[dict]:
    data = path.read_bytes()
    if data[:4] != b"MLOD":
        raise CheckError(f"{path}: not an MLOD p3d (magic {data[:4]!r})")
    _version, nlods = struct.unpack_from("<II", data, 4)
    offset = 12
    lods: list[dict] = []
    for index in range(nlods):
        sig = data[offset : offset + 4]
        offset += 4
        if sig != b"P3DM":
            raise CheckError(f"{path}: LOD {index} signature {sig!r} is not P3DM")
        _major, _minor, npoints, nnormals, nfaces = struct.unpack_from("<IIIII", data, offset)
        offset += 20
        offset += 4  # unknown flag
        offset += npoints * 16
        offset += nnormals * 12
        faces: list[tuple[str, str]] = []
        for _ in range(nfaces):
            offset += 4  # vertex count
            offset += 4 * 16  # always four vertex slots
            offset += 4  # flags
            texture, offset = read_asciiz(data, offset)
            material, offset = read_asciiz(data, offset)
            faces.append((texture, material))
        if data[offset : offset + 4] != b"TAGG":
            raise CheckError(f"{path}: LOD {index} missing TAGG")
        offset += 4
        selections: dict[str, set[int]] = {}
        properties: dict[str, str] = {}
        while True:
            offset += 1  # active flag
            name, offset = read_asciiz(data, offset)
            size = struct.unpack_from("<I", data, offset)[0]
            offset += 4
            payload = data[offset : offset + size]
            offset += size
            if name == "#EndOfFile#":
                break
            if name == "#Property#":
                key = payload[:64].split(b"\x00", 1)[0].decode("latin1")
                value = payload[64:128].split(b"\x00", 1)[0].decode("latin1")
                properties[key] = value
            elif not name.startswith("#"):
                if size < npoints + nfaces:
                    raise CheckError(f"{path}: LOD {index} selection {name!r} is truncated")
                face_bytes = payload[npoints : npoints + nfaces]
                selections[name] = {i for i, weight in enumerate(face_bytes) if weight}
        resolution = struct.unpack_from("<f", data, offset)[0]
        offset += 4
        lods.append(
            {
                "index": index,
                "resolution": resolution,
                "faces": faces,
                "selections": selections,
                "properties": properties,
            }
        )
    if offset != len(data):
        raise CheckError(f"{path}: {len(data) - offset} unread bytes after last LOD")
    return lods


def is_visual_or_view_pilot(resolution: float) -> bool:
    return resolution < 1000.0 or abs(resolution - VIEW_PILOT) < 0.01


def lod_label(resolution: float) -> str:
    if abs(resolution - VIEW_PILOT) < 0.01:
        return "View Pilot 1100"
    if resolution >= GEOMETRY_MIN:
        return "Geometry"
    return f"visual {resolution:.3f}"


def find_selection(selections: dict[str, set[int]], name: str) -> set[int] | None:
    if name in selections:
        return selections[name]
    lowered = {key.lower(): value for key, value in selections.items()}
    return lowered.get(name.lower())


def check_mesh(path: Path, cloth_selection: str) -> list[str]:
    errors: list[str] = []
    lods = parse_mlod(path)
    checked = [lod for lod in lods if is_visual_or_view_pilot(lod["resolution"])]
    if not checked:
        errors.append(f"{path.name}: no visual LOD or View Pilot found")
        return errors
    has_view_pilot = any(abs(lod["resolution"] - VIEW_PILOT) < 0.01 for lod in lods)
    if not has_view_pilot:
        errors.append(f"{path.name}: missing View Pilot LOD 1100")

    for lod in lods:
        label = lod_label(lod["resolution"])
        autocenter = lod["properties"].get("autocenter")
        if autocenter != "0":
            errors.append(f"{path.name} {label}: autocenter={autocenter!r}, expected '0'")

    for lod in checked:
        label = lod_label(lod["resolution"])
        faces: list[tuple[str, str]] = lod["faces"]
        if not faces:
            errors.append(f"{path.name} {label}: no faces")
            continue
        cloth_faces = {i for i, (tex, _mat) in enumerate(faces) if tex == CLOTH_TEX}
        leg_faces = {i for i, (tex, _mat) in enumerate(faces) if tex == SKIN_TEX}
        other_faces = set(range(len(faces))) - cloth_faces - leg_faces
        if other_faces:
            sample = sorted(other_faces)[:5]
            textures = sorted({faces[i][0] for i in other_faces})
            errors.append(
                f"{path.name} {label}: {len(other_faces)} faces are neither cloth nor legs "
                f"(sample {sample}, textures {textures})"
            )
        for i in cloth_faces:
            tex, mat = faces[i]
            if tex != CLOTH_TEX:
                errors.append(f"{path.name} {label}: cloth face {i} texture {tex!r}")
            if mat != CLOTH_MAT:
                errors.append(f"{path.name} {label}: cloth face {i} material {mat!r}")
        for i, (tex, mat) in enumerate(faces):
            if tex == CLOTH_TEX and mat != CLOTH_MAT:
                errors.append(f"{path.name} {label}: cloth material {mat!r} on face {i}")
            if mat == CLOTH_MAT and tex != CLOTH_TEX:
                errors.append(f"{path.name} {label}: cloth texture {tex!r} on face {i}")
            if tex == SKIN_TEX and mat != SKIN_MAT:
                errors.append(f"{path.name} {label}: leg material {mat!r} on face {i}")
            if mat == SKIN_MAT and tex != SKIN_TEX:
                errors.append(f"{path.name} {label}: leg texture {tex!r} on face {i}")

        cloth_sel = find_selection(lod["selections"], cloth_selection)
        personality = find_selection(lod["selections"], "personality")
        if cloth_sel is None:
            errors.append(f"{path.name} {label}: missing selection {cloth_selection}")
            continue
        if personality is None:
            errors.append(f"{path.name} {label}: missing selection personality")
            continue
        overlap = cloth_sel & personality
        if overlap:
            errors.append(
                f"{path.name} {label}: {cloth_selection} overlaps personality on {len(overlap)} faces"
            )
        if cloth_faces != cloth_sel:
            errors.append(
                f"{path.name} {label}: cloth faces {len(cloth_faces)} != {cloth_selection} "
                f"{len(cloth_sel)} (cloth not in selection {len(cloth_faces - cloth_sel)}, "
                f"selection not cloth {len(cloth_sel - cloth_faces)})"
            )
        if leg_faces != personality:
            errors.append(
                f"{path.name} {label}: leg faces {len(leg_faces)} != personality {len(personality)} "
                f"(legs not in personality {len(leg_faces - personality)}, "
                f"personality not legs {len(personality - leg_faces)})"
            )
        if not cloth_faces:
            errors.append(f"{path.name} {label}: no cloth faces with {CLOTH_TEX}")
        if not leg_faces:
            errors.append(f"{path.name} {label}: no leg faces with skin colour texture")
    return errors


def parse_model_cfg_sections(text: str) -> dict[str, list[str]]:
    classes: dict[str, list[str]] = {}
    for class_name in ("Skirt_Kilt_M", "Skirt_Kilt_F"):
        match = re.search(
            rf"class\s+{class_name}\s*:\s*Default\s*\{{(.*?)\n\t\}};",
            text,
            flags=re.S,
        )
        if not match:
            raise CheckError(f"model.cfg: missing class {class_name}")
        body = match.group(1)
        sections_match = re.search(r"sections\[\]\s*=\s*\{(.*?)\};", body, flags=re.S)
        if not sections_match:
            raise CheckError(f"model.cfg: {class_name} has no sections[]")
        sections = re.findall(r'"([^"]+)"', sections_match.group(1))
        classes[class_name] = sections
    return classes


def check_model_cfg(path: Path) -> list[str]:
    errors: list[str] = []
    text = path.read_text(encoding="utf-8")
    try:
        classes = parse_model_cfg_sections(text)
    except CheckError as exc:
        return [str(exc)]
    expected = {
        "Skirt_Kilt_M": ["camoMale", "personality"],
        "Skirt_Kilt_F": ["camoFemale", "personality"],
    }
    for class_name, want in expected.items():
        got = classes[class_name]
        if got != want:
            errors.append(f"model.cfg {class_name} sections {got} != {want}")
        if any(section.lower() == "zbytek" for section in got):
            errors.append(f"model.cfg {class_name} worn sections list zbytek")
    return errors


def main() -> int:
    errors: list[str] = []
    for path in (MALE_P3D, FEMALE_P3D, MODEL_CFG):
        if not path.is_file():
            errors.append(f"missing {path.relative_to(ROOT)}")
    if errors:
        for error in errors:
            print(f"FAIL: {error}")
        return 1

    try:
        errors.extend(check_mesh(MALE_P3D, "camomale"))
        errors.extend(check_mesh(FEMALE_P3D, "camofemale"))
        errors.extend(check_model_cfg(MODEL_CFG))
    except CheckError as exc:
        errors.append(str(exc))
    except Exception as exc:  # parser bugs should fail the check, not pass silently
        errors.append(f"checker crashed: {exc}")

    if errors:
        for error in errors:
            print(f"FAIL: {error}")
        return 1

    print("PASS: worn male/female kilt meshes and model.cfg match the required rules")
    return 0


if __name__ == "__main__":
    sys.exit(main())

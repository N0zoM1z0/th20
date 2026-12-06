#!/usr/bin/env python3
"""Rebuild and strictly verify the canonical 5,993B Animation Draw Boss."""
from __future__ import annotations

import importlib.util
from pathlib import Path
import subprocess
import sys
import tomllib

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
spec = importlib.util.spec_from_file_location(
    "coff_compare", ROOT / "scripts/compare-coff-function.py"
)
COFF = importlib.util.module_from_spec(spec)
assert spec.loader is not None
spec.loader.exec_module(COFF)

UNIT = "animation_draw_boss_5993"
SOURCE = ROOT / "src/AnimationDrawBoss.cpp"


def main() -> int:
    subprocess.run(
        [sys.executable, "scripts/build.py", "--unit", UNIT],
        cwd=ROOT, check=True
    )
    result = COFF.compare_unit(UNIT)
    assert result["result"] == "exact", result
    assert result["size"] == 5993 and result["matched_bytes"] == 5993, result
    assert result["compared_size"] == 6316, result
    assert result["matched_compared_bytes"] == 6316, result
    assert len(result["relocations"]) == 235, len(result["relocations"])

    with (ROOT / "config/match-units.toml").open("rb") as stream:
        unit = tomllib.load(stream)["units"][UNIT]
    assert "/Ob1" in unit["profile"] and "/Ob0" not in unit["profile"]

    source = SOURCE.read_text(encoding="utf-8")
    assert source.count("static __forceinline std::int32_t draw_shape_") == 4
    assert "float first_inherited_scale;" in source
    assert source.count("first_inherited_scale=animation_inherited_aux_scale_x(animation);") == 2
    for name in (
        "draw_shape_43c780_with_expanded_width",
        "draw_shape_43c780_with_reduced_width",
        "draw_shape_43df30_with_expanded_width",
        "draw_shape_43df30_with_reduced_width",
    ):
        assert name in source, name
    assert "__asm" not in source and "_emit(" not in source

    subprocess.run(
        [sys.executable, "scripts/verify-animation-draw-boss-native.py"],
        cwd=ROOT, check=True
    )
    print(
        "PASS canonical AnimationPoolOwner::draw: "
        "5993/5993 function bytes, 6316/6316 contribution bytes, "
        "235 relocations; /Od /Ob1 inline adapters and native CFG verified"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

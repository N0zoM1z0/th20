#!/usr/bin/env python3
"""Prepare a minimal MSVC STL overlay so the Opcode-6 helper TU can use C++14."""
from __future__ import annotations

import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from project import toolchain_paths  # noqa: E402

HEADERS = (
    "yvals_core.h",
    "type_traits",
    "utility",
    "tuple",
    "vector",
    "xstring",
    "atomic",
    "memory",
    "new",
    "__msvc_bit_utils.hpp",
    "xmemory",
    "xutility",
    "__msvc_int128.hpp",
    "xtr1common",
    "array",
    "forward_list",
    "list",
    "unordered_map",
    "functional",
)


def patch_guide(path: Path, anchor: str) -> None:
    text = path.read_text()
    pos = text.find(anchor)
    if pos < 0:
        raise RuntimeError(f"{path.name}: missing deduction-guide anchor {anchor!r}")
    guard = text.rfind("#if _HAS_CXX17", 0, pos)
    if guard < 0 or pos - guard > 1400:
        raise RuntimeError(f"{path.name}: no nearby _HAS_CXX17 guard for {anchor!r}")
    replacement = "#if _HAS_CXX17 && _MSVC_LANG >= 201703L"
    if text.startswith(replacement, guard):
        return
    text = text[:guard] + text[guard:].replace("#if _HAS_CXX17", replacement, 1)
    path.write_text(text)


def replace_once(path: Path, old: str, new: str) -> None:
    text = path.read_text()
    if new in text:
        return
    if old not in text:
        raise RuntimeError(f"{path.name}: missing patch anchor {old!r}")
    path.write_text(text.replace(old, new, 1))


def prepare_overlay(destination: Path | None = None) -> Path:
    _, vc, _ = toolchain_paths()
    include = vc / "include"
    overlay = destination if destination is not None else include / "gptweb-cxx14-overlay"
    overlay.mkdir(parents=True, exist_ok=True)
    for name in HEADERS:
        shutil.copy2(include / name, overlay / name)

    yvals = overlay / "yvals_core.h"
    replace_once(
        yvals,
        "#if _HAS_CXX17\n#define _INLINE_VAR inline",
        "#if _HAS_CXX17 && _MSVC_LANG >= 201703L\n#define _INLINE_VAR inline",
    )
    replace_once(
        yvals,
        "#if _HAS_CXX17\n#define _CONSTEXPR17 constexpr",
        "#if _HAS_CXX17 && _MSVC_LANG >= 201703L\n#define _CONSTEXPR17 constexpr",
    )

    patch_guide(overlay / "type_traits", "reference_wrapper(_Ty&) -> reference_wrapper<_Ty>;")
    patch_guide(overlay / "utility", "pair(_Ty1, _Ty2) -> pair<_Ty1, _Ty2>;")
    patch_guide(overlay / "tuple", "tuple(_Types...) -> tuple<_Types...>;")
    patch_guide(overlay / "vector", "vector(_Iter, _Iter, _Alloc = _Alloc()) ->")
    patch_guide(overlay / "xstring", "basic_string(_Iter, _Iter, _Alloc = _Alloc())")
    patch_guide(overlay / "atomic", "atomic(_Ty) -> atomic<_Ty>;")
    patch_guide(overlay / "memory", "shared_ptr(weak_ptr<_Ty>) -> shared_ptr<_Ty>;")
    patch_guide(overlay / "memory", "weak_ptr(shared_ptr<_Ty>) -> weak_ptr<_Ty>;")
    patch_guide(overlay / "array", "array(_First, _Rest...) ->")
    patch_guide(overlay / "forward_list", "forward_list(_Iter, _Iter, _Alloc = _Alloc()) ->")
    patch_guide(overlay / "list", "list(_Iter, _Iter, _Alloc = _Alloc()) ->")
    patch_guide(overlay / "unordered_map", "unordered_map(_Iter, _Iter, _Guide_size_type_t<_Alloc> = 0")
    patch_guide(overlay / "unordered_map", "unordered_multimap(_Iter, _Iter, _Guide_size_type_t<_Alloc> = 0")
    patch_guide(overlay / "functional", "function(_Ret(CALL_OPT*)(_Types...)) ->")

    int128 = overlay / "__msvc_int128.hpp"
    # Both signed and unsigned default constructors need this guard.
    old_guard = "#if !_HAS_CXX17 || (_HAS_CXX20 && !defined(__clang__) && !defined(__EDG__))"
    new_guard = "#if !_HAS_CXX17 || _MSVC_LANG < 201703L || (_HAS_CXX20 && !defined(__clang__) && !defined(__EDG__))"
    text = int128.read_text()
    if text.count(old_guard) != 2:
        raise RuntimeError("unexpected signed/unsigned int128 constructor guards")
    int128.write_text(text.replace(old_guard, new_guard))
    xtr1 = overlay / "xtr1common"
    replace_once(
        xtr1,
        "#if _HAS_CXX17\n    (is_same_v<_Ty, _Types> || ...);",
        "#if _HAS_CXX17 && _MSVC_LANG >= 201703L\n    (is_same_v<_Ty, _Types> || ...);",
    )

    # Variable templates are C++14; the inline specifier on them is C++17.
    for name in HEADERS:
        path = overlay / name
        text = path.read_text()
        text = re.sub(r"\binline(?=\s+constexpr\b)", "", text)
        path.write_text(text)
    return overlay


if __name__ == "__main__":
    print(prepare_overlay())

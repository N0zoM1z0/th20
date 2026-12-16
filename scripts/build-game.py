#!/usr/bin/env python3
"""Build and link the whole reconstructed game with the pinned MSVC toolchain.

Each source in config/match-units.toml contributes its canonical object; a
stale or missing object is rebuilt through build.py. The few sources without
match units are compiled with the common game profile. The link uses the
static CRT, as the original WinMainCRTStartup entry does. The resulting
executable is a runtime product only; it carries no exact credit.

usage: scripts/repo-python scripts/build-game.py [--no-build] [--keep-going]
"""
from __future__ import annotations

import argparse
import importlib.util
import json
import struct
import os
import subprocess
from concurrent.futures import ThreadPoolExecutor
import sys
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build" / "game"
GAME_PROFILE = ["/std:c++20", "/Od", "/Ob0", "/GS", "/Gy", "/Zl", "/arch:SSE2",
                "/fp:precise", "/sdl", "/EHsc"]
# Diagnostic variants of sources that already provide the same definitions.
EXCLUDED_SOURCES: set[str] = set()
LIBRARIES = [
    "libcmt.lib", "libcpmt.lib", "libvcruntime.lib", "libucrt.lib",
    "kernel32.lib", "user32.lib", "gdi32.lib", "ole32.lib", "oleaut32.lib",
    "uuid.lib", "dxguid.lib", "dinput8.lib", "dsound.lib", "d3d9.lib",
    "d3dx9.lib", "winmm.lib", "xinput.lib", "gdiplus.lib", "shell32.lib",
    "advapi32.lib", "wbemuuid.lib",
]


# Native objects that several reconstructed sources still address through
# separately declared member views. The link copy of each object binds those
# views to the container member at the same native offset (see
# docs/GAME_LINK.md); canonical objects are never modified.
CONTAINERS = {
    "?window_state@th20@@3UWindowState@1@A": (0x005B6758, 0x2138),
    "?process_sound@th20@@3USoundInf@1@A": (0x005BA830, 0x57E8),
    "?process_graphics@th20@@3UGraphics@1@A": (0x005C4D40, 0x0DE8),
}
IMAGE_REL_I386_DIR32 = 0x0006


def coff_symbols(data: bytes) -> tuple[list[tuple[str, int, int, int]], int, int]:
    """Return (name, section, storage class, raw index) records, symbol offset and count."""
    _, _, _, symoff, nsym, _, _ = struct.unpack_from("<HHIIIHH", data, 0)
    strings = symoff + nsym * 18
    records = []
    index = 0
    while index < nsym:
        raw, _, section, _, storage, aux = struct.unpack_from("<8sIhHBB", data, symoff + index * 18)
        if raw[:4] == b"\0\0\0\0":
            offset = strings + struct.unpack_from("<I", raw, 4)[0]
            name = data[offset:data.index(b"\0", offset)].decode("latin1")
        else:
            name = raw.rstrip(b"\0").decode("latin1")
        records.append((name, section, storage, index))
        index += 1 + aux
    return records, symoff, nsym


def defined_symbols(path: Path) -> set[str]:
    records, _, _ = coff_symbols(path.read_bytes())
    # External (2) and translation-unit-local (3) definitions; an alias for a
    # TU-local name would never bind anything.
    return {name for name, section, storage, _ in records if section > 0 and storage in (2, 3)}


def bind_member_views(source: Path, output: Path, views: dict[str, tuple[str, int]]) -> int:
    """Copy an object, retargeting DIR32 view references to container + offset."""
    data = bytearray(source.read_bytes())
    records, symoff, nsym = coff_symbols(bytes(data))
    by_index = {index: name for name, _, _, index in records}
    touched = {index: name for index, name in by_index.items() if name in views}
    if not touched:
        if output.exists():
            output.unlink()
        return 0
    strings_at = symoff + nsym * 18
    strings = bytearray(data[strings_at:])
    base_index = {name: index for name, section, storage, index in records if storage == 2}
    sections = {index: section for _, section, _, index in records}
    retarget = {}
    for index, name in touched.items():
        base = views[name][0]
        if sections[index] == 0:
            # An undefined view becomes another undefined reference to its container.
            offset = len(strings)
            strings += base.encode("latin1") + b"\0"
            struct.pack_into("<II", data, symoff + index * 18, 0, offset)
            retarget[index] = index
    appended = bytearray()
    for base in {views[touched[i]][0] for i in touched if i not in retarget}:
        if base not in base_index:
            offset = len(strings)
            strings += base.encode("latin1") + b"\0"
            appended += struct.pack("<IIIhHBB", 0, offset, 0, 0, 0, 2, 0)
            base_index[base] = nsym + len(appended) // 18 - 1
    count = 0
    nsec = struct.unpack_from("<H", data, 2)[0]
    for section in range(nsec):
        fields = struct.unpack_from("<8sIIIIIIHHI", data, 20 + section * 40)
        raw, relocs, nrelocs = fields[4], fields[5], fields[7]
        for r in range(nrelocs):
            at = relocs + r * 10
            vaddr, symbol, kind = struct.unpack_from("<IIH", data, at)
            if symbol not in touched:
                continue
            if kind != IMAGE_REL_I386_DIR32:
                raise ValueError(f"{source}: unsupported relocation {kind:#x} to {touched[symbol]}")
            base, delta = views[touched[symbol]]
            field = raw + vaddr
            struct.pack_into("<I", data, field, (struct.unpack_from("<I", data, field)[0] + delta) & 0xFFFFFFFF)
            struct.pack_into("<I", data, at + 4, retarget.get(symbol, base_index.get(base)))
            count += 1
    struct.pack_into("<I", strings, 0, len(strings))
    struct.pack_into("<I", data, 12, nsym + len(appended) // 18)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(bytes(data[:strings_at]) + bytes(appended) + bytes(strings))
    return count


def address_evidence(units: dict) -> tuple[dict[str, int], dict[int, set[str]]]:
    address: dict[str, int] = {}
    at: dict[int, set[str]] = {}
    for unit in units.values():
        entries = [(unit["symbol"], unit["target_address"])]
        entries += [(r["symbol"], r["target"]) for r in unit.get("relocations", []) if "target" in r]
        for name, value in entries:
            if name.startswith(("$", "??_C@")):
                continue
            at.setdefault(value, set()).add(name)
            # Compiler literal pools may serve as alias targets but are never aliased.
            if not name.startswith(("__real@", "__xmm@")):
                address.setdefault(name, value)
    return address, at


def placeholder_icon() -> bytes:
    """A generated 32x32, 24-bit icon: the container shape of the target's only
    icon image, with a placeholder picture (a gold diamond on dark blue). The
    original artwork is not copied."""
    pixels = bytearray()
    for y in range(32):                      # bottom-up rows
        for x in range(32):
            inside = abs(x - 15.5) + abs(y - 15.5) <= 13
            edge = inside and abs(x - 15.5) + abs(y - 15.5) > 11
            pixels += bytes((40, 170, 230) if edge else (60, 200, 250) if inside else (70, 30, 20))
    image = struct.pack("<IiiHHIIiiII", 40, 32, 64, 1, 24, 0, len(pixels) + 128, 0, 0, 0, 0)
    image += bytes(pixels) + bytes(128)      # AND mask: fully opaque
    return struct.pack("<HHH", 0, 1, 1) + struct.pack("<BBBBHHII", 32, 32, 0, 0, 1, 24, len(image), 22) + image


def resource_entries(data: bytes) -> dict:
    """(type, name, language) -> payload of a compiled .res file."""
    def ident(at):
        if struct.unpack_from("<H", data, at)[0] == 0xFFFF:
            return struct.unpack_from("<H", data, at + 2)[0], at + 4
        end = at
        while struct.unpack_from("<H", data, end)[0]:
            end += 2
        return data[at:end].decode("utf-16-le"), end + 2
    entries, at = {}, 0
    while at < len(data):
        size, header = struct.unpack_from("<II", data, at)
        kind, rest = ident(at + 8)
        name, rest = ident(rest)
        rest += -rest % 4
        language = struct.unpack_from("<H", data, rest + 6)[0]
        if size or kind != 0:
            entries[(kind, name, language)] = data[at + header:at + header + size]
        at += header + size
        at += -at % 4
    return entries


def original_resources(target: Path) -> dict:
    """(type, name, language) -> payload of the target's resource tree."""
    import pefile
    pe = pefile.PE(str(target))
    image = pe.get_memory_mapped_image()
    found = {}
    for kind in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        for name in kind.directory.entries:
            for language in name.directory.entries:
                data = language.data.struct
                found[(str(kind.name) if kind.name else kind.id, str(name.name) if name.name else name.id,
                       language.id)] = image[data.OffsetToData:data.OffsetToData + data.Size]
    return found


def compile_resources(cp, product: Path) -> Path:
    """Compile resources/th20.rc with the SDK resource compiler. When the
    locked target is present, every resource except the icon image must equal
    the target's; the build never needs the target."""
    lock, _, sdk = cp.toolchain_paths()
    (product / "th20.ico").write_bytes(placeholder_icon())
    output = product / "th20.res"
    output.unlink(missing_ok=True)
    rc = sdk / "bin" / lock["sdk_version"] / "x86" / "rc.exe"
    command = [*cp.shared_command("wine"), str(rc), "/nologo", "/i", cp.wine_path(product),
               "/fo", cp.wine_path(output), cp.wine_path(ROOT / "resources/th20.rc")]
    result = subprocess.run(command, cwd=ROOT, env=cp.compiler_environment(), capture_output=True, text=True)
    if result.returncode or not output.is_file():
        raise SystemExit(f"resource compiler failed:\n{result.stdout}{result.stderr}")
    built = resource_entries(output.read_bytes())
    target = ROOT / "resources/th20.exe"
    if target.is_file():
        original = original_resources(target)
        differ = sorted(str(key) for key in set(built) | set(original)
                        if key[0] != 3 and built.get(key) != original.get(key))
        if differ:
            raise SystemExit("resources differ from the target: " + ", ".join(differ))
        print(f"{len(built)} resources; all but the placeholder icon image equal the target's")
    else:
        print(f"{len(built)} resources (target absent, not compared)")
    return output


def load(path: Path, name: str):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def stale(source: str) -> set[str]:
    result = subprocess.run([sys.executable, "scripts/replay-exact-units.py", "--list-stale-sources"],
                            cwd=ROOT, check=True, capture_output=True, text=True)
    return set(result.stdout.split())


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--no-build", action="store_true", help="link existing objects only")
    parser.add_argument("--keep-going", action="store_true", help="continue past compile failures")
    parser.add_argument("--reverse", action="store_true",
                        help="link the game objects in reverse order into build/game/reordered "
                             "(a moved layout for position-independence checks)")
    args = parser.parse_args()
    product = OUT / "reordered" if args.reverse else OUT
    units = load(ROOT / "scripts/project.py", "project").load_toml(ROOT / "config/match-units.toml")["units"]
    objects: dict[str, Path] = {}
    first_unit: dict[str, str] = {}
    for name, unit in units.items():
        source = unit["source"]
        if not source.startswith("src/") or source in EXCLUDED_SOURCES:
            continue
        objects.setdefault(source, ROOT / unit["object"])
        first_unit.setdefault(source, name)
    extra = sorted(str(p.relative_to(ROOT)) for p in (ROOT / "src").glob("*.cpp")
                   if str(p.relative_to(ROOT)) not in objects
                   and str(p.relative_to(ROOT)) not in EXCLUDED_SOURCES)
    for source in extra:
        objects[source] = OUT / "extra" / (Path(source).stem + ".obj")

    failures = []
    if not args.no_build:
        jobs = max(1, int(os.environ.get("TH20_COMPILER_SLOTS", "1")))
        probe = load(ROOT / "scripts/project.py", "project")

        def current(source: str, output: Path) -> bool:
            receipt = output.with_suffix(".receipt.json")
            if not (output.is_file() and receipt.is_file()):
                return False
            record = json.loads(receipt.read_text())
            if record.get("inputs") != probe.source_fingerprint(ROOT / source):
                return False
            return all(Path(header).is_file() and probe.digest(Path(header)) == value
                       for header, value in record.get("headers", {}).items())

        tasks = []
        for source in sorted(stale("") & set(first_unit)):
            tasks.append((source, [sys.executable, "scripts/build.py", "--unit", first_unit[source]]))
        for source in extra:
            if not current(source, objects[source]):
                tasks.append((source, [str(ROOT / "scripts/compile-probe.sh"), source,
                                       str(objects[source].relative_to(ROOT)), *GAME_PROFILE]))

        def run(task):
            source, command = task
            print(f"compile {source}", flush=True)
            return source, subprocess.run(command, cwd=ROOT, capture_output=True, text=True)

        with ThreadPoolExecutor(jobs) as pool:
            for source, result in pool.map(run, tasks):
                if result.returncode:
                    failures.append(source)
                    print(result.stdout[-2000:] + result.stderr[-2000:])
        if failures and not args.keep_going:
            print(f"failed: {failures}")
            return 1
    missing = [s for s, o in objects.items() if not o.is_file()]
    if missing or failures:
        print(f"missing objects: {missing}\nfailed: {failures}")
        return 1

    # Bind declared views. Views inside a container become container offsets;
    # other undefined names alias a defined symbol at the same native address.
    address, at = address_evidence(units)
    defined: set[str] = set()
    per_object = {}
    for source in sorted(objects):
        names = defined_symbols(objects[source])
        per_object[source] = names
        defined |= names
    views = {}
    for name, value in address.items():
        for base, (start, size) in CONTAINERS.items():
            if name != base and start < value < start + size:
                views[name] = (base, value - start)
    link_objects = []
    rewritten = 0
    for source in sorted(objects):
        copy = OUT / "objects" / (Path(source).stem + ".obj")
        count = bind_member_views(objects[source], copy, views)
        rewritten += count
        link_objects.append(copy if count else objects[source])
    aliases = {}
    for name, value in address.items():
        if name in defined or name in views:
            continue
        targets = sorted(d for d in at.get(value, ()) if d in defined and d != name)
        # Prefer a named definition over a compiler literal of the same value.
        targets.sort(key=lambda d: d.startswith(("__real@", "__xmm@")))
        if targets:
            aliases[name] = targets[0]
    product.mkdir(parents=True, exist_ok=True)
    (product / "bindings.json").write_text(json.dumps(
        {"member_views": {k: [v[0], hex(v[1])] for k, v in sorted(views.items())},
         "aliases": dict(sorted(aliases.items()))}, indent=1) + "\n")
    print(f"{len(views)} member views ({rewritten} fields), {len(aliases)} same-address aliases")

    cp = load(ROOT / "scripts/compile-probe.py", "compile_probe")
    lock, vc = cp.attest_compiler()
    resources = compile_resources(cp, product)
    exe = product / "th20.exe"
    response = product / "link.rsp"
    lines = ["/NOLOGO", "/MACHINE:X86", "/SUBSYSTEM:WINDOWS", "/INCREMENTAL:NO",
             "/LARGEADDRESSAWARE", "/DYNAMICBASE", "/NXCOMPAT", "/SAFESEH:NO",
             "/OPT:REF", "/OPT:ICF", "/MANIFEST:NO", "/MAP:" + cp.wine_path(product / "th20.map"),
             "/OUT:" + cp.wine_path(exe)]
    lines += [f"/ALTERNATENAME:{name}={target}" for name, target in sorted(aliases.items())]
    lines += [cp.wine_path(path) for path in (link_objects[::-1] if args.reverse else link_objects)]
    lines += [cp.wine_path(resources)]
    lines += LIBRARIES
    response.write_text("\n".join(f'"{line}"' if " " in line else line for line in lines) + "\n")
    exe.unlink(missing_ok=True)
    command = [*cp.shared_command("wine"), str(vc / "bin/HostX64/x86/link.exe"), "@" + cp.wine_path(response)]
    result = subprocess.run(command, cwd=ROOT, env=cp.compiler_environment(), capture_output=True, text=True)
    (product / "link.log").write_text(result.stdout + result.stderr)
    print(result.stdout[-6000:] + result.stderr[-2000:])
    if result.returncode or not exe.is_file():
        print(f"link failed ({result.returncode}); see {(product / 'link.log').relative_to(ROOT)}")
        return 1
    print(f"linked {exe.relative_to(ROOT)} ({exe.stat().st_size} bytes) from {len(objects)} objects")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

#!/usr/bin/env python3
"""Install the rebuilt game into a Windows folder with a no-hit test launcher.
usage: scripts/repo-python scripts/package-windows.py --dest DIR --data GAME_DIR

Copies build/game/th20.exe as th20-reconstructed.exe, copies th20.dat and
thbgm.dat from GAME_DIR (the user's installed game) unless identical files
are already there, and writes run-no-hit-test.ps1/.bat. The launcher is pinned
to this build: it accepts only the copied executable's SHA-256, starts it,
and replaces the first byte of PlayerInf::apply_player_hit (located through
build/game/th20.map) with RET in memory, as docs/RUNTIME_PATCH.md describes
for the original. The file on disk is never modified."""
import argparse
import hashlib
import re
import shutil
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
HIT_SYMBOL = "?apply_player_hit@PlayerInf@@QAEXXZ"
PROLOGUE = bytes.fromhex("558bec83ec1c894dfc")  # push ebp; mov ebp,esp; sub esp,1C; mov [ebp-4],ecx

LAUNCHER = r'''param([string]$Executable = "")
$ErrorActionPreference = "Stop"

# No-hit test launcher for one rebuilt TH20 executable. A rebuild moves the
# hit handler, so every other hash is refused instead of guessing an address.
$ExpectedSha256 = "@SHA256@"
$HitRva = @RVA@
$ExpectedPrologue = [byte[]]@(@PROLOGUE@)
$ReturnInstruction = [byte[]]@(0xC3)

if ([string]::IsNullOrWhiteSpace($Executable)) {
    $Executable = Join-Path $PSScriptRoot "th20-reconstructed.exe"
}
$Executable = [System.IO.Path]::GetFullPath($Executable)

Add-Type -Language CSharp -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public static class Th20RuntimePatch {
    [DllImport("kernel32.dll", SetLastError = true)]
    public static extern bool ReadProcessMemory(IntPtr process, IntPtr address, [Out] byte[] buffer, UIntPtr size, out UIntPtr read);
    [DllImport("kernel32.dll", SetLastError = true)]
    public static extern bool WriteProcessMemory(IntPtr process, IntPtr address, byte[] buffer, UIntPtr size, out UIntPtr written);
    [DllImport("kernel32.dll", SetLastError = true)]
    public static extern bool VirtualProtectEx(IntPtr process, IntPtr address, UIntPtr size, uint protection, out uint old);
    [DllImport("kernel32.dll", SetLastError = true)]
    public static extern bool FlushInstructionCache(IntPtr process, IntPtr address, UIntPtr size);
}
'@

function Fail([string]$Operation) {
    throw "$Operation failed with Win32 error $([Runtime.InteropServices.Marshal]::GetLastWin32Error())"
}

function Read-Bytes($Process, [IntPtr]$Address, [int]$Count) {
    $Buffer = New-Object byte[] $Count
    $Read = [UIntPtr]::Zero
    if (-not [Th20RuntimePatch]::ReadProcessMemory($Process.Handle, $Address, $Buffer, [UIntPtr]::new([uint64]$Count), [ref]$Read)) {
        Fail "ReadProcessMemory"
    }
    if ($Read.ToUInt64() -ne $Count) { throw "ReadProcessMemory returned $($Read.ToUInt64()) of $Count bytes." }
    return $Buffer
}

$Game = $null
try {
    if (-not (Test-Path -LiteralPath $Executable -PathType Leaf)) { throw "Missing executable: $Executable" }
    $Actual = (Get-FileHash -LiteralPath $Executable -Algorithm SHA256).Hash.ToLowerInvariant()
    if ($Actual -ne $ExpectedSha256) {
        throw "Unsupported executable hash $Actual; this launcher accepts only $ExpectedSha256."
    }

    $Game = Start-Process -FilePath $Executable -WorkingDirectory ([System.IO.Path]::GetDirectoryName($Executable)) -PassThru
    $Deadline = [DateTime]::UtcNow.AddSeconds(10)
    $Base = [IntPtr]::Zero
    while ([DateTime]::UtcNow -lt $Deadline -and $Base -eq [IntPtr]::Zero) {
        if ($Game.HasExited) { throw "The game exited before the patch was installed." }
        try { $Game.Refresh(); $Base = $Game.MainModule.BaseAddress } catch { }
        if ($Base -eq [IntPtr]::Zero) { Start-Sleep -Milliseconds 50 }
    }
    if ($Base -eq [IntPtr]::Zero) { throw "Timed out locating the game module." }

    $Address = [IntPtr]($Base.ToInt64() + $HitRva)
    $Before = Read-Bytes $Game $Address $ExpectedPrologue.Length
    if ([BitConverter]::ToString($Before) -ne [BitConverter]::ToString($ExpectedPrologue)) {
        throw "Unexpected bytes at PlayerInf::apply_player_hit: $([BitConverter]::ToString($Before))"
    }

    # RET at the entry: a hit plays no effect, takes no life or power and
    # starts no death or respawn. Collision itself still runs.
    $Size = [UIntPtr]::new([uint64]1)
    $Old = 0
    if (-not [Th20RuntimePatch]::VirtualProtectEx($Game.Handle, $Address, $Size, 0x40, [ref]$Old)) { Fail "VirtualProtectEx" }
    try {
        $Written = [UIntPtr]::Zero
        if (-not [Th20RuntimePatch]::WriteProcessMemory($Game.Handle, $Address, $ReturnInstruction, $Size, [ref]$Written)) { Fail "WriteProcessMemory" }
        [void][Th20RuntimePatch]::FlushInstructionCache($Game.Handle, $Address, $Size)
    }
    finally {
        $Ignored = 0
        [void][Th20RuntimePatch]::VirtualProtectEx($Game.Handle, $Address, $Size, $Old, [ref]$Ignored)
    }
    $After = Read-Bytes $Game $Address 1
    if ($After[0] -ne 0xC3) { throw "The patch failed its read-back check." }

    Write-Host "TH20 reconstruction: no-hit patch installed in process $($Game.Id)." -ForegroundColor Green
    Write-Host "The executable on disk is unchanged; close the game to discard the patch."
    exit 0
}
catch {
    if ($null -ne $Game -and -not $Game.HasExited) { Stop-Process -Id $Game.Id -Force -ErrorAction SilentlyContinue }
    Write-Error $_ -ErrorAction Continue
    exit 1
}
'''

BATCH = """@echo off
setlocal
powershell.exe -NoLogo -NoProfile -ExecutionPolicy Bypass -File "%~dp0run-no-hit-test.ps1"
if errorlevel 1 (
    echo.
    echo The no-hit launch failed. The executable was not modified.
    pause
    exit /b 1
)
endlocal
"""

README = """TH20 reconstruction build
=========================

th20-reconstructed.exe   the game rebuilt from the reconstructed sources
                         (commit @COMMIT@, SHA-256 @SHA256@)
th20.dat, thbgm.dat      game data, copied from your installed game
run-no-hit-test.bat      starts the game with hits ignored (no death, no
                         life or power loss); patches memory only

Run th20-reconstructed.exe directly to play normally. The icon is a
placeholder. Scores, replays and settings go to the same user folder as the
original game.
"""


def hit_rva(map_text: str) -> int:
    base = int(re.search(r"Preferred load address is ([0-9a-fA-F]+)", map_text).group(1), 16)
    match = re.search(r"\s" + re.escape(HIT_SYMBOL) + r"\s+([0-9a-fA-F]{8})\s", map_text)
    if not match:
        raise SystemExit(f"{HIT_SYMBOL} not in the map")
    return int(match.group(1), 16) - base


def file_bytes_at_rva(image: bytes, rva: int, count: int) -> bytes:
    pe = struct.unpack_from("<I", image, 0x3C)[0]
    sections, optional = struct.unpack_from("<H", image, pe + 6)[0], struct.unpack_from("<H", image, pe + 20)[0]
    for index in range(sections):
        at = pe + 24 + optional + index * 40
        size, address, raw_size, raw = struct.unpack_from("<IIII", image, at + 8)
        if address <= rva < address + max(size, raw_size):
            return image[raw + rva - address:raw + rva - address + count]
    raise SystemExit(f"RVA {rva:#x} is in no section")


def same_file(a: Path, b: Path) -> bool:
    return b.is_file() and a.stat().st_size == b.stat().st_size and a.stat().st_mtime <= b.stat().st_mtime


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--dest", required=True, type=Path)
    parser.add_argument("--data", required=True, type=Path, help="installed game folder with th20.dat and thbgm.dat")
    parser.add_argument("--commit", default="")
    args = parser.parse_args()

    exe = ROOT / "build/game/th20.exe"
    image = exe.read_bytes()
    rva = hit_rva((ROOT / "build/game/th20.map").read_text(errors="replace"))
    if file_bytes_at_rva(image, rva, len(PROLOGUE)) != PROLOGUE:
        raise SystemExit("unexpected bytes at PlayerInf::apply_player_hit; refusing to write a launcher")
    sha = hashlib.sha256(image).hexdigest()

    args.dest.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(exe, args.dest / "th20-reconstructed.exe")
    for name in ("th20.dat", "thbgm.dat"):
        if not same_file(args.data / name, args.dest / name):
            shutil.copy2(args.data / name, args.dest / name)
    prologue = ", ".join(f"0x{b:02X}" for b in PROLOGUE)
    launcher = LAUNCHER.replace("@SHA256@", sha).replace("@RVA@", f"0x{rva:08X}").replace("@PROLOGUE@", prologue)
    (args.dest / "run-no-hit-test.ps1").write_bytes(launcher.replace("\n", "\r\n").encode("utf-8-sig"))
    (args.dest / "run-no-hit-test.bat").write_bytes(BATCH.replace("\n", "\r\n").encode("ascii"))
    readme = README.replace("@COMMIT@", args.commit or "unknown").replace("@SHA256@", sha)
    (args.dest / "README.txt").write_bytes(readme.replace("\n", "\r\n").encode("utf-8"))
    print(f"installed {args.dest} (sha256 {sha}, apply_player_hit RVA {rva:#x})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

# Shared Factory tools

Ghidra, JDK and the Wine executable are provided by the common Factory
installation. This repository's compiler and Ghidra frontends use that runtime.
The local launcher works without Factory MCP or a network connection:

```bash
./scripts/shared_runtime.py --describe ghidra
./scripts/shared_runtime.py java -- -version
./scripts/shared_runtime.py --describe wine
./scripts/shared_runtime.py wine -- cmd /c ver
./scripts/shared_runtime.py winepath -- -w "$PWD/build/probe.obj"
```

Use the existing repository Ghidra script for its target checks and project
lock. Direct headless arguments can also be passed with
`./scripts/shared_runtime.py ghidra -- ...`. Keep the original locked tool
version; moving the installation does not authorize changing tool hashes.

The ignored `.tools/shared-runtimes.json` chooses the installed versions,
repository-owned Wine prefix and architecture. `.tools/ghidra`, `.tools/jdk`
and `.tools/factory-runtime.py` are local selectors. Factory's provisioner
refreshes them if its checkout moves. Do not copy a complete installation into
this repository or borrow another game's prefix/project. Consult Factory
`docs/shared-runtimes.md` for provisioning and sandbox mounts.

Java home, temporary files, settings and caches stay below this repository's
`.analysis/factory-runtime/ghidra`. The existing analyzer project, compiler
profile, target and exactness evidence stay here too. Wine's normal prefix is
selected from this repository's configuration, independently of an ambient
`WINEPREFIX`. An explicit local probe prefix can be selected with
`./scripts/shared_runtime.py --prefix .analysis/probe-prefix wine -- ...`.
External prefixes must be the exact legacy path configured for this game.
Do not use the operator's global Wine prefix. Factory rejects prefixes already
owned by another repository and serializes Wine launches within this game.
Use existing headless/Xvfb compiler wrappers where required. Historical
verifier recipes naming system Wine retain the same shared binary and their
recorded game-specific prefix/profile.

Read-only source access to other registered games remains available through
Factory for cross-reference. Shared tools do not grant writes to their mutable
state. Ordinary analysis and source browsing do not require a full replay.

The remaining large local directories are the installed MSVC 19.44.35211 /
Windows SDK 10.0.26100.0 payload under `.tools/msvc` and this game's mutable
Wine prefix under `.tools/wine`. A prefix is required game state, not a second
Wine installation. Factory's current MSVC 14.10/v141-xp package is a different
compiler and cannot replace TH20's locked payload. Share a matching installation
only after checking its complete compiler/SDK contents; keep the same local
selector path and this game's prefix. Download caches and superseded manifests
are disposable.

TH20 now keeps a desktop-x86 subset of this installation: the locked HostX64/x86
compiler/linker, desktop x86 CRT and SDK libraries, configured include trees,
SDK x86/x64 host tools, x86 runtime DLLs and release D3DX. ARM64/x64 target
libraries, OneCore/UWP libraries, managed/packaging/test components, old SDK tools,
Clang sanitizer/fuzzer libraries and unused D3DX variants have been removed.
Keep the entire TH20 Wine prefix. The local tools occupy about 2.14 GiB.

The reduced payload passed Win32/DirectX compile/link/runtime smoke, Win32
resource compilation, and desktop C++ EH/RTTI/PMR execution with static/dynamic
release/debug CRTs. Fresh private objects for AnimationTextureFinalize2745,
InputDeviceFrame, EclRuntimeTick, EclRuntimeLifetime, ProgressFileLoad and
CardHudResult1522 passed all 18 complete canonical comparisons, including owned
extents and relocations. Current canonical products and captured headers were
unchanged; other providers retained their prior evidence.

For a private `/MDd` runtime probe, supply both the x86 Microsoft.VC143.DebugCRT
DLLs and `Windows Kits/10/bin/10.0.26100.0/x86/ucrt/ucrtbased.dll` in its runtime
search path. Copying only the VC debug DLLs leaves a missing UCRT dependency;
this failure occurs with the full installation too. Keep that SDK DLL.

## Wine setup for a standalone build

On a fresh clone, install Wine and Python 3 and run `scripts/bootstrap-tools.sh`
as shown in [Play on Windows](../README.md#play-on-windows). The following
commands attach the public Factory launcher and select a dedicated 64-bit TH20
Wine prefix (the locked compiler is the x64-hosted MSVC). Run them once from
the TH20 checkout; a provisioned checkout keeps its existing configuration.

```bash
(
  set -eu
  test ! -e .tools/shared-runtimes.json
  factory="$PWD/../touhou-reconstruction-factory"
  if [ ! -d "$factory/.git" ]; then
    git clone https://github.com/N0zoM1z0/touhou-reconstruction-factory.git "$factory"
    git -C "$factory" checkout --detach b6932ea73908977f09c486dcf7bf53327ff76fe3
  fi

  wine_bin="$factory/.factory/shared-tools/wine/bin"
  mkdir -p "$wine_bin"
  for tool in wine winepath wineserver; do
    test -x "/usr/bin/$tool"
    if [ ! -x "$wine_bin/$tool" ]; then
      ln -s "/usr/bin/$tool" "$wine_bin/$tool"
    fi
  done
  ln -s "$(realpath "$factory/runtime/run.py")" .tools/factory-runtime.py

  printf '{"schema_version":1,"repository_id":"th20","owner_token":"%s","wine_prefix":".tools/wine","wine_arch":"win64"}\n' \
    "$(cat /proc/sys/kernel/random/uuid)" > .tools/shared-runtimes.json
  python3 -B scripts/shared_runtime.py --describe wine
)
```

This setup supports the game build and exact comparison. For headless Ghidra
queries, provision the locked Ghidra and JDK through Factory
([Factory provisioning](https://github.com/N0zoM1z0/touhou-reconstruction-factory/blob/main/docs/shared-runtimes.md)).

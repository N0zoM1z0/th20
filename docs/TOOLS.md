# Tool routing

> Current workflow: follow the **Highest priority** section in `AGENTS.md`.
> Prefer affected exact comparisons and useful Markdown knowledge. Ordinary
> notes do not require full CI, native replay or document-hash/pin refreshes.
> Older broad validation instructions apply only when their impact is relevant.


Use `scripts/repo-python` for all Python commands, following TH10's interpreter
selection convention. It resolves paths from the script location, so it also
works from another directory. An explicit `TH20_PYTHON` path or command takes
precedence; otherwise the repository's `.venv/bin/python` is preferred. A
present but broken or mismatched repository environment fails without silently
switching interpreters. Python subprocesses inherit the selected interpreter
through `sys.executable`.

Python 3.11+ is required. The local environment must provide pefile 2024.8.26
and Capstone 5.0.6, pinned in `config/python-requirements.txt` and checked against
`config/tools.lock.toml`. A fresh public checkout without `.venv` can use a
compatible system Python for standard-library checks. Optional packages may be
absent there; any installed package must match its pin. Decoder-dependent
commands require the provisioned environment. The wrapper does not install
packages or change the working directory.

| Need | Command | Evidence boundary |
| --- | --- | --- |
| Documentation or artifact cleanup | `git diff --check`, local-link and protected-hash checks | unchanged reconstruction inputs: zero builds, tests or replays; reuse passing evidence |
| Reproduce installed tools | `scripts/bootstrap-tools.sh` | pinned downloads/commits; ignored local tools |
| Check installed binaries/versions | `scripts/repo-python scripts/doctor.py` | locked critical tool fingerprints and banners |
| Check Japanese variant provenance | `scripts/repo-python scripts/verify-provenance.py --fetch` | immutable independent registry + supplied files |
| Attest exact target | `scripts/repo-python scripts/verify-target.py` | SHA-256/MD5/size/PE/section hashes |
| Attest Ghidra database | `scripts/repo-python scripts/ghidra.py check` | original file bytes, loaded metadata and complete mapped code |
| Inspect target semantics | `scripts/repo-python scripts/ghidra.py query/decompile` | attested read-only view; provisional meanings |
| Inspect complete instruction interval | `scripts/repo-python scripts/ghidra.py query OUTPUT disassemble_range COUNT START INCLUSIVE_END` | existing listing, independent of inferred function membership; no database changes |
| Locate decoded operand scalars | `scripts/repo-python scripts/ghidra.py query OUTPUT operand_scalars LIMIT START INCLUSIVE_END VALUE...` | read-only bounded listing navigation; matches do not establish ownership or absence |
| Audit whole dispatcher and tables | `scripts/repo-python scripts/audit-dispatcher.py --help` | locked PE, explicit complete interval/tables and Ghidra export; no exact credit |
| Rank target-wide leads | `scripts/repo-python scripts/ghidra.py architecture` | private metrics, no automatic source/origin promotion |
| Compile explicit probe | `scripts/compile-probe.sh SOURCE build/OUTPUT.obj FLAGS...` | x86 COFF + freshness receipt |
| Compile configured unit | `scripts/repo-python scripts/build.py --unit NAME` | pinned compiler, explicit unit profile |
| Strict canonical comparison | `scripts/repo-python scripts/compare-coff-function.py --unit NAME --json` | all bytes + explicit relocations |
| Cold replay affected units | `scripts/repo-python scripts/replay-exact-units.py --source src/EnemyState.cpp` | select actual affected providers; serial builds; skip unchanged graphs |
| Validate tracking | `scripts/repo-python scripts/validate-tracking.py --require-target` | ledger consistency; does not prove exactness |
| Report/generate state | `scripts/repo-python scripts/report-reconstruction-status.py`, `scripts/repo-python scripts/progress.py` | ledger-derived, not prose-derived |
| Compile/link/runtime smoke | `scripts/repo-python scripts/toolchain-smoke.py` | infrastructure only, zero reconstruction credit |
| Basic public checks | `scripts/repo-python scripts/ci.py` | public-tree syntax, ledgers and build configuration; no private tools or target |
| Comparator tests | `scripts/repo-python scripts/ci.py --full` | adds synthetic exact-oracle fixtures when relevant tools change |

`.venv` pins pefile/capstone for raw-PE/disassembly experiments and Tree-sitter
0.25.2/C++ grammar 0.23.4 for the explicit reference-body inventory. The
control plane runs with Python's standard library. Decoder and reference-parser
tests additionally exercise the pinned optional packages when present; a public
checkout without those packages skips these optional tests. reccmp 0.1.6 and
objdiff 3.8.0 are supporting navigation/diff tools; the canonical exact gate is
the relocation-aware comparator. `objdiff.json` starts empty until reference
objects are independently prepared; its build routing is configured.

## Bounded decoded operand navigation

`operand_scalars` searches only existing Ghidra instructions in one mapped memory
block, with an end-minus-start span at most 0x20000. Values accept decimal,
0x-prefixed hexadecimal and leading-zero octal integers, then normalize to 32 bits. LIMIT bounds returned matching
instructions, with explicit truncation and scanned/returned counts. Each result
reports address, containing function if known, operand index and original scalar
width. The script checks cancellation and never creates instructions, changes
function membership or writes target/database bytes. Every invocation uses the
normal full target/database attestation. CORE119 exercised this operation through
two fresh attested queries, scanning 10,453 and 23,733 decoded instructions.

Use matches to select full producer/consumer bodies for further review. Immediate
values and displacements can be numerically equal without sharing a field role;
listing omissions and indirect access make absence an invalid ownership or padding
proof. See [Animation binding evidence](evidence/ANIMATION_BINDING_RECONSTRUCTION.md).

## Parallel builds

`TH20_COMPILER_SLOTS=N` lets `compile-probe.py` run N compilers at once
(default 1). `build-game.py` compiles stale objects with that many jobs and
treats an extra source as stale when its source or any recorded header
changed. Parsed TOML is cached under `build/.toml-cache`, keyed by content
hash, which cuts a per-unit comparison from about 7 s to under 1 s.

## Semantic batch tools

`scripts/semantic/` contains the rename, view-folding and verification tools
of the semantic phase; [SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md#tools)
describes each one. Their scratch output goes to `build/semantic/`.

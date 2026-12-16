# Documentation index

Each kind of knowledge has one home. Live totals come from the ledgers in
`config/` and `scripts/report-reconstruction-status.py`, not from prose.

## Read first

| Page | Role |
| --- | --- |
| [RE_HANDOFF.md](RE_HANDOFF.md) | Current state, protected inputs and the next work |
| [PROJECT_GUIDE.md](PROJECT_GUIDE.md) | How the engine works: the frame, the scheduler, scripts, gameplay and replays |
| [SOURCE_MAP.md](SOURCE_MAP.md) | Where each subsystem's code lives and which class a file family implements |
| [SEMANTIC_INDEX.md](SEMANTIC_INDEX.md) | Declarations, protocol domains and deliberately numeric values |

## Names and ownership

| Page | Role |
| --- | --- |
| [ORIGINAL_NAMES.md](ORIGINAL_NAMES.md) | ZUN's class names from RTTI and allocation labels, with the former reconstruction names |
| [ORIGINAL_SOURCE_FILES.md](ORIGINAL_SOURCE_FILES.md) | Which original source file each address range came from |
| [ARCHITECTURE.md](ARCHITECTURE.md) | Target inventory, owner structure and open questions |
| [semantic-name-proposals/](semantic-name-proposals) | Evidence tables behind member names and protocol values |

## Policy and method

| Page | Role |
| --- | --- |
| [SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md) | Rules for naming, representation and semantic batches |
| [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md) | Accepted semantic batches and their evidence |
| [RE_WORKFLOW.md](RE_WORKFLOW.md) | Reconstruction and acceptance workflow |
| [BUILD_MATCHING.md](BUILD_MATCHING.md) | Compiler profiles and matching idioms |
| [ORACLES.md](ORACLES.md) | What each comparison proves |
| [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) | Durable cross-module findings |
| [RE_OPEN_BOSS_BACKLOG.md](RE_OPEN_BOSS_BACKLOG.md) | The two functions that are not exact |

## Whole game

| Page | Role |
| --- | --- |
| [GAME_LINK.md](GAME_LINK.md) | Linking and running the rebuilt game |
| [POSITION_INDEPENDENCE.md](POSITION_INDEPENDENCE.md) | Why the link does not depend on original addresses |
| [REPLAY_TESTING.md](REPLAY_TESTING.md) | Frame-by-frame replay comparison with the original |
| [RUNTIME_PATCH.md](RUNTIME_PATCH.md) | Runtime launcher for the original game |

## Target, tools and references

| Page | Role |
| --- | --- |
| [TARGET_PROVENANCE.md](TARGET_PROVENANCE.md) | The locked executable and its version labels |
| [TOOLS.md](TOOLS.md), [SHARED_TOOLS.md](SHARED_TOOLS.md), [GHIDRA.md](GHIDRA.md) | Toolchain, shared runtime and the attested Ghidra workflow |
| [PROGRESS.md](PROGRESS.md) | Progress report commands |
| [REFERENCE_REVIEW.md](REFERENCE_REVIEW.md), [REFERENCE_FUNCTION_REVIEW.md](REFERENCE_FUNCTION_REVIEW.md), [REFERENCE_SUPPORT_REVIEW.md](REFERENCE_SUPPORT_REVIEW.md) | Review of the external reference reconstruction |

## Evidence notes

[evidence/](evidence) holds the dated per-function and per-topic notes
written while matching: native frontiers, compiler experiments, origin
reviews and exact proofs. The ledgers cite them as evidence, and
[EVIDENCE_INDEX.md](EVIDENCE_INDEX.md) indexes them by subsystem. They use
the class names and status of their time; current status is in the ledgers
and current names are in [ORIGINAL_NAMES.md](ORIGINAL_NAMES.md).

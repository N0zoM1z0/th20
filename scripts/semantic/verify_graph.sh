#!/usr/bin/env bash
# Rebuild every stale object (receipt-tracked headers) in parallel, link,
# compare all units in parallel, then run the PI verifier.
# usage: scripts/semantic/verify_graph.sh TAG   (JOBS, default 12: compile and compare jobs)
set -u
tag=${1:-verify}; mkdir -p build/semantic; out=build/semantic/$tag
TH20_COMPILER_SLOTS=${JOBS:-12} nice -n 15 scripts/repo-python scripts/build-game.py --keep-going > $out-build.log 2>&1
echo "compiled $(grep -c '^compile' $out-build.log)"; grep -E "error C|LNK[0-9]|^failed|linked" $out-build.log | sort | uniq -c | sort -rn | head -8 | cut -c1-220
JOBS=${JOBS:-12} nice -n 15 scripts/repo-python scripts/semantic/compare_all_units.py $out-compare.log
tail -1 $out-compare.log; grep -A2 '^FAIL' $out-compare.log | head -12 | cut -c1-220
scripts/repo-python scripts/verify-game-pi.py > /dev/null 2>&1
scripts/repo-python -c "
import json; d=json.load(open('build/game/pi-report.json')); print('PI', d['units'], d['relocation_fields'], d['failures'])
b=json.load(open('build/game/bindings.json')); print('views', len(b['member_views']), 'aliases', len(b['aliases']))"

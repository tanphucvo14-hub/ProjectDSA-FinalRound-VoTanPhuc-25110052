# Week 1 Evidence

This folder stores evidence that can be independently opened and verified.

## GitHub Actions — latest successful run

- Workflow: **C build and tests**
- Run: [Run #23 — success](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/48555964112)
- Tested commit: [08d7066](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/08d706643bf10e46c617582c00371127c4a20d74)
- Job: `build-and-test`
- Result: all job steps completed successfully.

Verified steps:
1. Check out repository
2. Build with warnings enabled (`make clean all`)
3. Run correctness tests (`make test`)
4. Run bounded benchmark smoke test (`make benchmark-smoke`)

This CI run verifies the source state at the linked commit. It is a bounded smoke benchmark, **not** the complete 480-trial benchmark.

## Evidence still to add from the student's own computer

The following items are intentionally not fabricated. Add them only after actually running the commands on the target Windows environment:

- [ ] Screenshot or terminal log of the local GCC build.
- [ ] Complete output of `sorting_lab.exe --test`.
- [ ] Output and generated CSV files from the bounded smoke benchmark.
- [ ] Full benchmark output and raw/summary CSV files, once the full experiment is completed.

See [the detailed test evidence record](../../docs/TEST_EVIDENCE.md) for commands and scope.

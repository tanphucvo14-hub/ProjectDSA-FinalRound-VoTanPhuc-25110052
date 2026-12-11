# Week 1 Evidence

This folder stores evidence that can be independently opened and verified.

## GitHub Actions verification recorded

- Workflow: **C build and tests**
- Run: [Run #30 — success](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/48724672317)
- Tested commit: [2543ed3](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/2543ed3527515ecca671d7f172803bfb1f1ca124)
- Job: `build-and-test`
- Environment: GitHub-hosted Ubuntu runner
- Result: all build-and-test steps completed successfully.

Verified steps:
1. Check out repository.
2. Build with warnings enabled (`make clean all`).
3. Run correctness tests (`make test`).
4. Run bounded benchmark smoke test (`make benchmark-smoke`).

This confirms the build, correctness-test command, and bounded smoke benchmark for the linked commit. It is **not** the complete 480-trial benchmark or the real-world 100,000-record workload.

## Seven commits cited in the Week 1 report

All seven commit IDs below were looked up in this repository and resolve to their own GitHub commit pages:

1. [3ccb40f](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/3ccb40fc5d612208fae59b45d0556c279d7c959c) — add sorting algorithm implementation.
2. [23d48c4](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/23d48c45cb378b8163ec99d868f713e4d59e362d) — add complexity analysis.
3. [902ad10](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/902ad10def8ef9301b0a314e7ae020269915d31e) — add automated test cases.
4. [5422d58](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/5422d58173775ec4b075602eda903cb22122be34) — strengthen tests with deterministic random data and invalid inputs.
5. [04a1dd1](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/04a1dd1e9df7453030c58a6034926de7ccfce093) — add preliminary system design.
6. [a070ac7](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/a070ac7c38058faa7443781fa917001215564592) — add self-explanation document.
7. [6011fb5](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/6011fb5c309dc83a53e3e0838ab2dc6767de6f09) — add AI usage log.

## Evidence still to add from the student's own computer

The following items are intentionally not fabricated. Add them only after actually running the commands on the target Windows environment:

- [ ] Screenshot or terminal log of the local GCC build.
- [ ] Complete output of `sorting_lab.exe --test`.
- [ ] Output and generated CSV files from the bounded smoke benchmark.
- [ ] Full benchmark output and raw/summary CSV files, once the full experiment is completed.

See [the detailed test evidence record](../../docs/TEST_EVIDENCE.md) for commands and scope.

# Week 3 Evidence

This directory stores reproducible evidence for the Week 3 work. Do not add screenshots or results that were not produced by an actual run.

## Planned evidence

- `benchmark-analysis/`: preserved Week 2 benchmark input files or a provenance note, plus analysis outputs.
- `workload/`: generated 100,000+ record input, run logs, and validation output.
- `resource-measurements/`: raw wall-clock, memory, and I/O measurements with environment details.
- `screenshots/`: selected terminal and GitHub Actions screenshots where required by the course.

## Existing source data

The Week 2 480-trial artifact is available from [GitHub Actions run 50226587513](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513), artifact [week2-full-safe-benchmark](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513/artifacts/17195337243). It contains 480 raw rows and 96 summary rows and expires on 18 March 2027.

The 100,000-record workload is preserved in [CI run 51095445720](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51095445720), artifact [week3-record-workload](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51095445720/artifacts/17562054200). It contains the shuffled input CSV, 9 sorted output files, raw and summary measurements, and `environment.txt`; it expires on 22 March 2027.

Analysis documents: [Week 3 benchmark analysis](../../docs/WEEK3_BENCHMARK_ANALYSIS.md) and [100,000-record workload analysis](../../docs/WEEK3_RECORD_WORKLOAD_ANALYSIS.md).

## Evidence integrity

- Keep raw measurements separate from interpretation.
- Record the exact command, seed, environment, and date for each run.
- Do not edit raw CSV output by hand.
- Clearly label incomplete or failed runs; never report partial output as a completed experiment.

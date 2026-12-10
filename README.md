# Island Bridge Planner — Case Study 123

Find the minimum number of water cells needed to connect any two four-connected islands in a binary grid. The C++17 implementation includes connected-component labelling, a repeated-BFS baseline, multi-source BFS, a small-grid oracle, a CLI, a React interface, benchmarking, charts, and academic deliverables.

## Algorithms
Land is labelled with a four-directional BFS. The baseline runs a water BFS per island and records the nearest different island; it takes O(KRC) time for K islands. Multi-source BFS expands simultaneously from every island, maintaining owner, distance, and parent arrays; it runs in O(RC) time and space. Bridge length counts water cells only. Diagonals are not allowed.

## Structure
`src/` C++ CLI and algorithms; `include/` public types; `frontend/` React/Vite UI; `backend/` Express adapter that calls only fixed C++ commands; `tests/` test data; `benchmarks/` benchmark driver and CSV outputs; `graphs/` charts; `docs/` design; `reports/` DOCX/PDF; `presentation/` four-slide deck; `viva/` Q&A; `data/` sample input.

## Prerequisites
C++17 compiler, Make, Python 3 with Pandas and Matplotlib, Node.js/npm, and LibreOffice for document exports. The core and CLI need no third-party C++ libraries.

## Build and run
```sh
make
printf '1 5\n1 0 0 0 1\n' | ./build/island_bridge compare
printf '3 4\n1 0 0 1\n0 0 0 0\n1 1 0 0\n' | ./build/island_bridge multi
./build/island_bridge random 20 20 123 25
./build/island_bridge --help
```
Commands: `baseline`, `multi`, `compare`, `test`, `random [rows cols seed density_percent]`. Inputs begin with positive row and column counts and then exactly that many 0/1 values. Errors go to stderr.

Example for `printf '1 5\n1 0 0 0 1\n' | ./build/island_bridge multi`: the program reports 2 islands and a minimum bridge of 3 water cells, with the coordinate path and operation counters.

## Tests
`make test` compares both algorithms and the small-grid oracle on fixed cases and 500 deterministic random maps (seed 123), and validates the reconstructed multi-source path. `python3 tests/run_tests.py` also checks the CLI fixtures and invalid values. Cases cover fewer than two islands, diagonal proximity, narrow channels, and multiple islands.

## Benchmarks
`make bench` runs five repetitions for 32, 64, 128, and 256 square maps at 10% and 35% random land density, plus few-island, many-island, narrow-channel, and large-open-water scenarios. It checks baseline agreement and writes raw/summary CSV and three Matplotlib graphs. Runtime values are measured; auxiliary storage is an implementation-based estimate, not process peak RSS. Machine details are in `benchmarks/environment.txt`.

## Web app
Build the C++ binary first. In `backend/`, run `npm start` (the HTTP adapter uses only Node built-ins); in another terminal run `cd frontend && npm install && npm run dev`. The React UI posts a rectangular binary grid to the local JSON endpoint, which accepts a fixed algorithm choice and invokes the compiled executable without a shell.

## Deliverables
See `docs/algorithm_design.md`, `reports/Island_Bridge_Planner_Report.docx`, `reports/Island_Bridge_Planner_Report.pdf`, `presentation/Island_Bridge_Planner_Presentation.pptx`, `viva/Viva_Questions_and_Answers.md`, and the `graphs/` directory. See benchmark CSVs for raw values.

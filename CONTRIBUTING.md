# Contributing to Havoc

Thank you for your interest in contributing to **Havoc**, an open-source C++17 bitboard UCI chess engine! Whether you're fixing a bug, optimizing move generation, improving search/evaluation, or helping with documentation, your contributions are welcome.

## Getting Started

### Prerequisites
- A C++17-compatible compiler (`g++` or `clang++`)
- `make`
- Optional: Python 3 with `python-chess` (for running engine-vs-engine matches via `fight.py`)

### Building Locally
```bash
git clone https://github.com/ChairSleeper/havoc.git
cd havoc
make
./havoc
```

To clean build artifacts:
```bash
make clean
```

## Project Layout

```text
havoc/
├── Makefile            # Build configuration (C++17, -O2, -Wall -Wextra)
├── source/
│   ├── board.h / .cpp  # Bitboard representation, Zobrist hashing, UCI/SAN conversion
│   ├── move.h / .cpp   # Attack tables, move legality, MakeMove, GenerateLegalMoves
│   └── main.cpp        # Evaluation, Quiescence, Alpha-Beta MiniMax, FEN loader, UCI loop
├── fight.py            # Local engine-vs-engine match runner (python-chess)
└── docs/               # Project website (static HTML/CSS/JS)
```

## How to Contribute

1. **Fork** the repository and clone your fork.
2. **Create a feature branch** from `main`:
   ```bash
   git checkout -b feat/your-feature-name
   ```
3. **Make your changes** cleanly and keep commits focused.
4. **Verify your changes** (see [Testing & Verification](#testing--verification)).
5. **Open a Pull Request** describing what changed, why, and any benchmark or `perft` results.

## Testing & Verification

- **Compiler warnings**: Ensure `make` compiles cleanly with `-Wall -Wextra` and zero new warnings.
- **Move generation**: Any changes to `board.*` or `move.*` must be verified with `perft` on:
  - **Startpos**: `rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1`
  - **Kiwipete**: `r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1`
- **UCI sanity check**: Verify basic UCI commands (`uci`, `isready`, `position startpos moves e2e4`, `go depth 4`, `quit`) respond as expected.
- **Strength changes**: For search or evaluation changes, test against `main` (e.g., via `fight.py` or `cutechess-cli` / `fastchess`) and include the results in your PR.

## Good First Areas to Contribute

- **Performance**: Magic bitboards for sliding pieces, incremental Zobrist updates, make/unmake instead of copying `Board`.
- **Search**: Transposition table, iterative deepening, MVV-LVA / killer / history move ordering, null-move pruning, LMR.
- **Evaluation**: Tapered eval (middlegame/endgame), king safety, passed pawns, mobility.
- **UCI & Tooling**: Time management (`wtime`/`btime`/`movetime`), `perft` CLI command, automated CI tests.

## Code Style

- Follow C++17 conventions and keep dependencies minimal (standard library only for the engine).
- Prefer clear, readable code over premature micro-optimizations unless backed by benchmarks.
- Keep PRs focused on a single feature or bug fix.

## Community

Have questions or want to discuss engine ideas? Join our Discord server (link in `README.md`) or open a GitHub Issue / Discussion before starting large refactors.

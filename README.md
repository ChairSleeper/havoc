# Havoc

An open-source C++17 bitboard UCI chess engine. Contributions are open.

## Build
```bash
make
./engines/havoc
```

To build with a custom binary name (output goes to `engines/<name>`):
```bash
make NAME=havoc_v2
./engines/havoc_v2
```

## Project Structure
```text
havoc/
├── Makefile            # Build configuration (outputs to engines/)
├── source/
│   ├── AI/search.h/.cpp # Evaluation, Quiescence, Alpha-Beta MiniMax
│   ├── board.h / .cpp  # Bitboard representation, Zobrist hashing, SAN/UCI helpers
│   ├── move.h / .cpp   # Attack tables, move legality, MakeMove, GenerateLegalMoves
│   ├── uci.h / .cpp    # FEN loader and UCI protocol loop
│   └── main.cpp        # Minimal CLI entry point (--help, man, UCILoop)
├── engines/            # Compiled engine binaries
├── fight.py            # Multicore engine-vs-engine & self-play match runner
├── docs/               # Project website (static HTML/CSS/JS)
└── files/              # Architecture & UCI documentation (PDF / DOCX)
```

## UCI Commands
Supports standard UCI (`uci`, `isready`, `ucinewgame`, `position`, `go`, `quit`). Run `./engines/havoc --help` or `./engines/havoc man` for details.

## Contributing
Contributions are welcome! See [CONTRIBUTING.md](CONTRIBUTING.md) for build instructions, `perft` verification steps, and good first areas to work on.

## Community & Website
- **Website**: [chairsleeper.github.io/havoc](https://chairsleeper.github.io/havoc/)
- **Discord**: [Join the Havoc Discord](https://discord.gg/myDXET893U)

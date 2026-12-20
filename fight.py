import os
import shlex
from concurrent.futures import ProcessPoolExecutor, as_completed
try:
    import readline  # enables Up/Down arrow command history in input()
except ImportError:
    pass
import chess
import chess.engine


def resolve_engine(name: str) -> str:
    in_engines = os.path.join(".", "engines", name)
    if os.path.isfile(in_engines) and os.access(in_engines, os.X_OK):
        return in_engines
    local = os.path.join(".", name)
    if os.path.isfile(local) and os.access(local, os.X_OK):
        return local
    return name


def play_game(white_name: str, black_name: str, d_white: int, d_black: int, verbose: bool = True):
    white_exe = resolve_engine(white_name)
    black_exe = resolve_engine(black_name)
    white_engine = chess.engine.SimpleEngine.popen_uci([white_exe])
    black_engine = chess.engine.SimpleEngine.popen_uci([black_exe])

    board = chess.Board()
    white_limit = chess.engine.Limit(depth=d_white)
    black_limit = chess.engine.Limit(depth=d_black)

    try:
        ply = 1
        while not board.is_game_over(claim_draw=True):
            if board.turn == chess.WHITE:
                engine = white_engine
                name = f"{white_name} (W, d={d_white})"
                limit = white_limit
            else:
                engine = black_engine
                name = f"{black_name} (B, d={d_black})"
                limit = black_limit

            result = engine.play(board, limit, info=chess.engine.INFO_SCORE)
            board.push(result.move)

            if verbose:
                score = result.info.get("score")
                eval_str = str(score.white()) if score else "N/A"
                print(f"\nMove {ply} - {name}: {result.move} | Eval: {eval_str}")
                print(board)
            ply += 1

        outcome = board.outcome(claim_draw=True)
        winner = outcome.winner if outcome else None
        result_str = outcome.result() if outcome else "*"
        term_name = outcome.termination.name if outcome else "UNKNOWN"
        return winner, result_str, term_name, ply - 1
    finally:
        white_engine.quit()
        black_engine.quit()


def _worker_game(args):
    game_idx, white_name, black_name, d_white, d_black, p1_is_white = args
    winner, result_str, term_name, plies = play_game(
        white_name, black_name, d_white, d_black, verbose=False
    )
    return game_idx, white_name, black_name, p1_is_white, winner, result_str, term_name, plies


def run_parallel_match(e1: str, e2: str, d1: int, d2: int, n: int, cores: int, label: str) -> None:
    tasks = []
    for game_idx in range(1, n + 1):
        e1_is_white = (game_idx % 2 == 1)
        if e1_is_white:
            tasks.append((game_idx, e1, e2, d1, d2, True))
        else:
            tasks.append((game_idx, e2, e1, d2, d1, False))

    w = d = l = 0
    done = 0
    with ProcessPoolExecutor(max_workers=cores) as pool:
        futures = [pool.submit(_worker_game, t) for t in tasks]
        for fut in as_completed(futures):
            game_idx, white_name, black_name, e1_is_white, winner, _, term_name, plies = fut.result()
            done += 1
            if winner is not None:
                e1_won = (winner == chess.WHITE and e1_is_white) or (
                    winner == chess.BLACK and not e1_is_white
                )
                if e1_won:
                    w += 1
                    res_str = f"{e1} won"
                else:
                    l += 1
                    res_str = f"{e2} won"
            else:
                d += 1
                res_str = "Draw"

            print(
                f"Game {done}/{n} (#{game_idx}: {white_name} vs {black_name}): "
                f"{res_str} [{term_name}, {plies} plies] | Score: {w}-{d}-{l}"
            )

    print(f"\nFinal Score ({label}, {n} games, {cores} cores): W-D-L = {w}-{d}-{l}")


def run_selfplay(engine_name: str, d1: int, d2: int, games: int, cores: int) -> None:
    if games == 1:
        winner, result_str, term_name, plies = play_game(engine_name, engine_name, d1, d2, verbose=True)
        if winner == chess.WHITE:
            msg = f"{engine_name} (White, d={d1}) wins!"
        elif winner == chess.BLACK:
            msg = f"{engine_name} (Black, d={d2}) wins!"
        else:
            msg = "Draw!"
        print(f"\n{msg} [{result_str} - {term_name}] in {plies} plies")
    else:
        run_parallel_match(
            engine_name, engine_name, d1, d2, games, cores,
            f"{engine_name} selfplay d={d1} vs d={d2}"
        )


def prompt_int(prompt: str, default: int | None = None) -> int:
    raw = input(prompt).strip()
    if not raw and default is not None:
        return default
    return int(raw)


def main() -> None:
    max_cpus = os.cpu_count() or 1
    print(f"Havoc Match Runner (CPUs available: {max_cpus}) — type 'help' for commands, 'quit' to exit.")
    while True:
        try:
            line = input(">> ").strip()
        except (EOFError, KeyboardInterrupt):
            print()
            break

        if not line:
            continue
        if line in ("quit", "exit"):
            break
        if line == "help":
            print("Commands:")
            print("  <Engine> --selfplay <D1> <D2>   Self-play (D1=White depth, D2=Black depth)")
            print("  <Engine1> vs <Engine2>          Run a Best-of-N match (alternating colors)")
            print("  quit                            Exit")
            continue

        tokens = shlex.split(line)
        if len(tokens) == 4 and tokens[1] == "--selfplay":
            try:
                d1 = int(tokens[2])
                d2 = int(tokens[3])
                games = prompt_int("games (default 1) = ", default=1)
                cores = 1 if games == 1 else max(1, prompt_int(f"cores (default {max_cpus}) = ", default=max_cpus))
            except ValueError:
                print("Error: depths, games, and cores must be integers.")
                continue
            run_selfplay(tokens[0], d1, d2, games, cores)
        elif len(tokens) == 3 and tokens[1].lower() == "vs":
            e1, e2 = tokens[0], tokens[2]
            try:
                depth = prompt_int("depth = ")
                match_type = input("type of match (a. best of N, b. tournament): ").strip().lower()
                if match_type in ("a", "best of n"):
                    n = prompt_int("N = ")
                    cores = max(1, prompt_int(f"cores (default {max_cpus}) = ", default=max_cpus))
                    run_parallel_match(e1, e2, depth, depth, n, cores, f"{e1} vs {e2}, depth={depth}")
                elif match_type in ("b", "tournament"):
                    print("Tournament mode requires more than 2 engines (not implemented yet).")
                else:
                    print("Unknown match type. Choose 'a' or 'b'.")
            except ValueError:
                print("Error: depth, N, and cores must be integers.")
        else:
            print("Unknown command. Type 'help' for usage.")


if __name__ == "__main__":
    main()

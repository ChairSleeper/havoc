#pragma once
#include "../board.h"
#include "../move.h"

int eval(const Board& b);
void OrderMoves(const Board& b, MoveList& moves);
int Quiescence(const Board& b, bool turn, int alpha, int beta);
int MiniMax(const Board& b, int depth, bool turn, int alpha, int beta, History& hist);
Move FindBestMove(const Board& b, MoveList moves, bool turn, int depth, History& hist);
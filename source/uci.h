#pragma once
#include "board.h"
#include "move.h"
#include "AI/search.h"
#include <string>

void LoadFEN(Board& b, const std::string& fen, bool& turn);
void UCILoop();
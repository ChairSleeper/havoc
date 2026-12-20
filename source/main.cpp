#include "board.h"
#include "uci.h"
#include <iostream>
#include <string>

static void printHelp(){
    std::cout <<
        "Havoc - C++17 Bitboard UCI Chess Engine\n\n"
        "Usage:\n"
        "  ./havoc            Start in UCI mode (reads commands from stdin)\n"
        "  ./havoc --help     Show this help message\n"
        "  ./havoc man        Show manual / UCI command reference\n\n"
        "UCI Commands:\n"
        "  uci                Identify engine and enter UCI mode\n"
        "  isready            Check if engine is ready (replies: readyok)\n"
        "  ucinewgame         Reset board and repetition history\n"
        "  position startpos [moves <m1> <m2> ...]\n"
        "                     Set starting position and apply moves\n"
        "  position fen <fen> [moves <m1> <m2> ...]\n"
        "                     Set position from FEN and apply moves\n"
        "  go [depth <N>]     Search to depth N (default: 4)\n"
        "                     Outputs: info depth <N> time <ms> pv <move>\n"
        "                              bestmove <move>\n"
        "  quit               Exit the engine\n";
}

int main(int argc, char* argv[]){
    if(argc > 1){
        std::string arg = argv[1];
        if(arg == "--help" || arg == "-h" || arg == "man"){
            printHelp();
            return 0;
        }
    }

    InitZobrist();
    UCILoop();
    return 0;
}

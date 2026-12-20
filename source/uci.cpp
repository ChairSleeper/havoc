#include "uci.h"
#include <chrono>
#include <iostream>
#include <sstream>

void LoadFEN(Board& b,const std::string& fen,bool& turn){
    b.pieces.fill(0ULL);
    b.castlingRights = 0;
    b.enPassantSq = -1;
    std::istringstream ss(fen);
    std::string boardPart,sidePart,castlePart,epPart;
    ss >> boardPart >> sidePart >> castlePart >> epPart;
    int rank = 7,file = 0;
    for(char c : boardPart){
        if(c=='/'){rank--;file = 0;}
        else if(c>='1' && c<='8'){file += (c - '0');}
        else{
            int sq = rank * 8 + file;
            int p = -1;
            switch(c){
                case 'P': p = WP; break;
                case 'N': p = WN; break;
                case 'B': p = WB; break;
                case 'R': p = WR; break;
                case 'Q': p = WQ; break;
                case 'K': p = WK; break;
                case 'p': p = BP; break;
                case 'n': p = BN; break;
                case 'b': p = BB; break;
                case 'r': p = BR; break;
                case 'q': p = BQ; break;
                case 'k': p = BK; break;
            }
            if(p!=-1){b.pieces[p] |= (1ULL << sq);}
            file++;
        }
    }

    turn = (sidePart=="w");
    // Verify these 4 bits match castlingRights order in move.cpp
    for(char c : castlePart){
        if(c=='K'){b.castlingRights |= 0b0001;}
        if(c=='Q'){b.castlingRights |= 0b0010;}
        if(c=='k'){b.castlingRights |= 0b0100;}
        if(c=='q'){b.castlingRights |= 0b1000;}
    }
    if(epPart!="-" && epPart.size()==2){
        b.enPassantSq = (epPart[1] - '1') * 8 + (epPart[0] - 'a');
    }
    b.UpdateBoard();
}

void UCILoop(){
    Board b;
    bool turn = true;
    History hist;
    hist.keys[hist.ply++] = HashBoard(b,turn);
    std::string line;
    while(std::getline(std::cin,line)){
        if(line.empty()){continue;}
        std::istringstream ss(line);
        std::string cmd;
        ss >> cmd;
        if(cmd=="uci"){
            std::cout<<"id name havoc"<<std::endl;
            std::cout<<"id author Harsh Thalwal"<<std::endl;
            std::cout<<"uciok"<<std::endl;
        }else if(cmd=="isready"){
            std::cout<<"readyok"<<std::endl;
        }else if(cmd=="ucinewgame"){
            b = Board();
            turn = true;
            hist.ply = 0;
            hist.keys[hist.ply++] = HashBoard(b,turn);
        }else if(cmd=="position"){
            std::string token;
            ss >> token;
            if(token=="startpos"){
                b = Board();
                turn = true;
                ss >> token; // consumes "moves" if present
            }else if(token=="fen"){
                std::string fen;
                while(ss >> token && token!="moves"){
                    fen += token + " ";
                }
                LoadFEN(b,fen,turn);
            }
            hist.ply = 0;
            hist.keys[hist.ply++] = HashBoard(b,turn);
            if(token=="moves"){
                std::string moveStr;
                while(ss >> moveStr){
                    int from,to,promo = -1;
                    if(strToMove(moveStr,from,to,promo,turn)){
                        MakeMove(b,from,to,promo);
                        turn = !turn;
                        if(hist.ply<1024){hist.keys[hist.ply++] = HashBoard(b,turn);}
                    }
                }
            }
        }else if(cmd=="go"){
            int depth = 4;
            std::string token;
            while(ss >> token){
                if(token=="depth"){ss >> depth;}
            }
            MoveList moves = GenerateLegalMoves(b,turn);
            if(moves.count==0){
                std::cout<<"bestmove 0000"<<std::endl;
            }else{
                auto start = std::chrono::steady_clock::now();
                Move best = FindBestMove(b,moves,turn,depth,hist);
                auto end = std::chrono::steady_clock::now();
                auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
                std::string bestStr = moveToStr(best.from,best.to,best.promotion);
                std::cout<<"info depth "<<depth<<" time "<<ms<<" pv "<<bestStr<<std::endl;
                std::cout<<"bestmove "<<bestStr<<std::endl;
            }
        }else if(cmd=="quit"){
            break;
        }
    }
}
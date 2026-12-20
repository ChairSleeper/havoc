#include "search.h"
#include <array>
#include <utility>

int eval(const Board& b){
    int Pawn = 100;
    int Rook = 500;
    int Knight = 300;
    int Bishop = 300;
    int Queen = 900;
    int King = 9999;
    int whiteTotal = 0;
    int blackTotal = 0;

    static const std::array<int,64> PawnTable = {
        0,0,0,0,0,0,0,0,
        50,50,50,50,50,50,50,50,
        10,10,20,30,30,20,10,10,
        5,5,10,25,25,10,5,5,
        0,0,0,20,20,0,0,0,
        5,-5,-10,0,0,-10,-5,5,
        5,10,10,-20,-20,10,10,5,
        0,0,0,0,0,0,0,0
    };

    static const std::array<int,64> KnightTable = {
        -50,-40,-30,-30,-30,-30,-40,-50,
        -40,-20,0,0,0,0,-20,-40,
        -30,0,10,15,15,10,0,-30,
        -30,5,15,20,20,15,5,-30,
        -30,0,15,20,20,15,0,-30,
        -30,5,10,15,15,10,5,-30,
        -40,-20,0,5,5,0,-20,-40,
        -50,-40,-30,-30,-30,-30,-40,-50
    };

    static const std::array<int,64> BishopTable = {
        -20,-10,-10,-10,-10,-10,-10,-20,
        -10,0,0,0,0,0,0,-10,
        -10,0,5,10,10,5,0,-10,
        -10,5,5,10,10,5,5,-10,
        -10,0,10,10,10,10,0,-10,
        -10,10,10,10,10,10,10,-10,
        -10,5,0,0,0,0,5,-10,
        -20,-10,-10,-10,-10,-10,-10,-20
    };

    static const std::array<int,64> RookTable = {
        0,0,0,0,0,0,0,0,
        5,10,10,10,10,10,10,5,
        -5,0,0,0,0,0,0,-5,
        -5,0,0,0,0,0,0,-5,
        -5,0,0,0,0,0,0,-5,
        -5,0,0,0,0,0,0,-5,
        -5,0,0,0,0,0,0,-5,
        0,0,0,5,5,0,0,0
    };

    static const std::array<int,64> QueenTable = {
        -20,-10,-10,-5,-5,-10,-10,-20,
        -10,0,0,0,0,0,0,-10,
        -10,0,5,5,5,5,0,-10,
        -5,0,5,5,5,5,0,-5,
        0,0,5,5,5,5,0,-5,
        -10,5,5,5,5,5,0,-10,
        -10,0,5,0,0,0,0,-10,
        -20,-10,-10,-5,-5,-10,-10,-20
    };

    static const std::array<int,64> KingMiddleTable = {
        -30,-40,-40,-50,-50,-40,-40,-30,
        -30,-40,-40,-50,-50,-40,-40,-30,
        -30,-40,-40,-50,-50,-40,-40,-30,
        -30,-40,-40,-50,-50,-40,-40,-30,
        -20,-30,-30,-40,-40,-30,-30,-20,
        -10,-20,-20,-20,-20,-20,-20,-10,
        20,20,0,0,0,0,20,20,
        20,30,10,0,0,10,30,20
    };

    for(int i=0;i<64;i++){
        std::uint64_t mask = 1ULL<<i;
        if(!(b.BitBoard & mask)){continue;}
        int mirror = (7-(i/8))*8+(i%8);
        if(b.pieces[BP] & mask){blackTotal += Pawn + PawnTable[i];}
        else if(b.pieces[BR] & mask){blackTotal += Rook + RookTable[i];}
        else if(b.pieces[BN] & mask){blackTotal += Knight + KnightTable[i];}
        else if(b.pieces[BB] & mask){blackTotal += Bishop + BishopTable[i];}
        else if(b.pieces[BQ] & mask){blackTotal += Queen + QueenTable[i];}
        else if(b.pieces[BK] & mask){blackTotal += King + KingMiddleTable[i];}
        else if(b.pieces[WP] & mask){whiteTotal += Pawn + PawnTable[mirror];}
        else if(b.pieces[WR] & mask){whiteTotal += Rook + RookTable[mirror];}
        else if(b.pieces[WN] & mask){whiteTotal += Knight + KnightTable[mirror];}
        else if(b.pieces[WB] & mask){whiteTotal += Bishop + BishopTable[mirror];}
        else if(b.pieces[WQ] & mask){whiteTotal += Queen + QueenTable[mirror];}
        else if(b.pieces[WK] & mask){whiteTotal += King + KingMiddleTable[mirror];}
    }
    return whiteTotal - blackTotal;
}

void OrderMoves(const Board& b,MoveList& moves){
    int swapIndex = 0;
    std::uint64_t allPawns = b.pieces[WP] | b.pieces[BP];
    for(int i=0;i<moves.count;i++){
        bool isCapture = (b.BitBoard & (1ULL<<moves.moves[i].to)) != 0;
        bool isEnPassant = (moves.moves[i].to==b.enPassantSq) && ((allPawns & (1ULL<<moves.moves[i].from)) != 0);
        if(isCapture || isEnPassant){
            std::swap(moves.moves[i],moves.moves[swapIndex]);
            swapIndex++;
        }
    }
}

int Quiescence(const Board& b,bool turn,int alpha,int beta){
    int standPat = eval(b);
    if(turn){
        if(standPat>=beta){return beta;}
        if(standPat>alpha){alpha = standPat;}
    }else{
        if(standPat<=alpha){return alpha;}
        if(standPat<beta){beta = standPat;}
    }
    MoveList moves = GenerateLegalMoves(b,turn);
    OrderMoves(b,moves);
    uint64_t enemy = turn ? b.Black : b.White;
    for(int i=0;i<moves.count;i++){
        uint64_t toBit = 1ULL << moves.moves[i].to;
        bool isCapture = (enemy & toBit) || (moves.moves[i].to==b.enPassantSq && (b.pieces[turn ? WP : BP] & (1ULL << moves.moves[i].from)));
        if(!isCapture && moves.moves[i].promotion==-1){continue;}
        Board tem = b;
        MakeMove(tem,moves.moves[i].from,moves.moves[i].to,moves.moves[i].promotion);
        int score = Quiescence(tem,!turn,alpha,beta);
        if(turn){
            if(score>=beta){return beta;}
            if(score>alpha){alpha = score;}
        }else{
            if(score<=alpha){return alpha;}
            if(score<beta){beta = score;}
        }
    }
    return turn ? alpha : beta;
}
int MiniMax(const Board& b,int depth,bool turn,int alpha,int beta,History& hist){
    uint64_t key = HashBoard(b,turn);
    if(IsRepetition(hist,key)){return 0;}
    if(depth==0){return Quiescence(b,turn,alpha,beta);}
    MoveList moves = GenerateLegalMoves(b,turn);
    if(moves.count==0){
        if(IsInCheck(b,turn)){
            return turn ? (-100000 - depth) : (100000 + depth);
        }
        return 0;
    }
    OrderMoves(b,moves);
    hist.keys[hist.ply++] = key;
    if(turn){
        int MaxScore = -999999;
        for(int i=0;i<moves.count;i++){
            Board tem = b;
            MakeMove(tem,moves.moves[i].from,moves.moves[i].to,moves.moves[i].promotion);
            int score = MiniMax(tem,depth-1,!turn,alpha,beta,hist);
            if(score>MaxScore){MaxScore = score;}
            alpha = alpha<score ? score : alpha;
            if(beta<=alpha){break;}
        }
        hist.ply--;
        return MaxScore;
    }else{
        int MinScore = 999999;
        for(int i=0;i<moves.count;i++){
            Board tem = b;
            MakeMove(tem,moves.moves[i].from,moves.moves[i].to,moves.moves[i].promotion);
            int score = MiniMax(tem,depth-1,!turn,alpha,beta,hist);
            if(score<MinScore){MinScore = score;}
            beta = beta<score ? beta : score;
            if(beta<=alpha){break;}
        }
        hist.ply--;
        return MinScore;
    }
}

Move FindBestMove(const Board& b,MoveList moves,bool turn,int depth,History& hist){
    if(moves.count==0){return Move{};}
    OrderMoves(b,moves);
    int alpha = -999999;
    int beta = 999999;
    int bestScore = turn ? -999999 : 999999;
    Move bestMove = moves.moves[0];
    for(int i=0;i<moves.count;i++){
        Board tem = b;
        MakeMove(tem,moves.moves[i].from,moves.moves[i].to,moves.moves[i].promotion);
        int score = MiniMax(tem,depth-1,!turn,alpha,beta,hist);
        if(turn){
            if(score>bestScore){
                bestScore = score;
                bestMove = moves.moves[i];
            }
            if(score>alpha){alpha = score;}
        }else{
            if(score<bestScore){
                bestScore = score;
                bestMove = moves.moves[i];
            }
            if(score<beta){beta = score;}
        }
    }
    return bestMove;
}
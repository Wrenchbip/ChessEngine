#include <iostream>
#include <vector>
#include <random>
#include <cstdint>
#include <chrono> // not used currently, but may be implented in later iteration for the clock
#include "chess.hpp"

using namespace chess;


static std::string gameState = "";

char pieceRepresentation(Piece piece){
    char pieces[] = { 'P', 'N', 'B', 'R', 'Q', 'K', 'p', 'n', 'b', 'r', 'q', 'k'};
    
    return pieces[piece];
    
}

void printBoard(const chess::Board& board) {
    std::cout << "  +---+---+---+---+---+---+---+---+" << std::endl;
    for (int rank = 7; rank >= 0; rank--) {
        std::cout << (rank + 1) << " | ";
        for (int file = 0; file < 8; file++) {
            chess::Square sq = chess::Square(rank * 8 + file);
            chess::Piece piece = board.at(sq);
            
            if (piece == chess::Piece::NONE) {
                std::cout << ((rank + file) % 2 == 0 ? " " : ".") << " | ";
            } else {
                std::cout << pieceRepresentation(piece) << " | ";
            }
        }
        std::cout << std::endl << "+---+---+---+---+---+---+---+---+" << std::endl;
    }
    std::cout << "    a   b   c   d   e   f   g   h" <<std::endl;
    std::cout << "Side to move: " << (board.sideToMove() == chess::Color::WHITE ? "White" : "Black") << std::endl;
}

bool gameOver(chess::Board& board) {
    chess::Movelist moves;
    chess::movegen::legalmoves(moves, board);
    if(moves.size() == 0){
        if(board.inCheck())
            gameState = "You win!"; // will be implemented further in later iterations as ui is streamlined
    }else{
        gameState = "draw :/";
    }
        
    
    return moves.size() == 0 || board.isInsufficientMaterial();
}

float evalnFunc(Board board){ // 
    float score;

    board.pieces();

}

int main(){
    srand(time(0));

    Board board;
    
    printBoard(board);
    Movelist moveList;
    

    Move blackMove;
    Move whiteMove;
    std::string whiteMoveNotation;

    
    while(gameOver(board)){
        chess::movegen::legalmoves(moveList, board);
        do{
            whiteMoveNotation = ""; // currently I'm only having the human play white, as I feel it doesn't matter much since the computer is only playing random moves
            std::cout << "Please input the move you would like: "; // the notation does not indicate pieces or capture currently, just the from and to square
            std::cin >> whiteMoveNotation;                          // this is because the library being used takes that notation, I'll make it more user-friendly in later iterations
            whiteMove = uci::uciToMove(board, whiteMoveNotation);
        }while(whiteMoveNotation.length() != 4 || !(std::find(std::begin(moveList), std::end(moveList), whiteMove) != std::end(moveList)));
        
        board.makeMove(whiteMove);
        printBoard(board);

        //black move, random legal move for now
        chess::movegen::legalmoves(moveList, board);
        blackMove = moveList[rand() % moveList.size()];
        board.makeMove(blackMove);
        printBoard(board);



    }


    return 0;

}
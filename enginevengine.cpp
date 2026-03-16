#include <iostream>
#include <vector>
#include <random>
#include <cstdint>
#include "chess.hpp"

using namespace chess; // not using std namespace because it was causing some conflicts on certain lines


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
    std::cout << "    a   b   c   d   e   f   g   h" << std::endl;
    std::cout << "Side to move: " << (board.sideToMove() == chess::Color::WHITE ? "White" : "Black") << std::endl;

}

bool gameOver(chess::Board& board) {
    chess::Movelist moves;
    chess::movegen::legalmoves(moves, board);
          
    return moves.size() == 0 || board.isInsufficientMaterial();
}

int main(){
    srand(time(0));

    Board board;
    
    printBoard(board);
    Movelist moveList;
    

    Move blackMove;
    Move whiteMove;
    std::string whiteMoveNotation;
    int count = 1;
    // because the game is random, I am going to limit the number of moves
    
    while(!gameOver(board) && count < 100){
        chess::movegen::legalmoves(moveList, board);
        // an evaluate function would go here once I develop it, the first one will just be accounting for material, and lines with checkmate
        whiteMove = moveList[rand() % moveList.size()];
        
        board.makeMove(whiteMove);
        printBoard(board);

        //black move, random legal move for now
        chess::movegen::legalmoves(moveList, board);
        //evaluate here as well
        blackMove = moveList[rand() % moveList.size()]; // implement evaluation function, first case would be just material count however many moves deep
        board.makeMove(blackMove);
        printBoard(board);

    }


    return 0;

}
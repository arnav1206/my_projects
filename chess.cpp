#include <iostream>
#include <cmath>
#include <cstdlib>
#include <string>
using namespace std;
class Board;
class Piece {
    protected:
        bool white;

    public:
        Piece(bool w) { white = w; }
        bool isWhite() { return white; }
        virtual char symbol() = 0;
        virtual bool validMove(Board* board,int strtRow,int strtColumn,int finalRow,int finalColumn)=0;
        virtual ~Piece(){}
};

class Board {
    private:
        Piece* grid[8][8];

    public:
        Board();
        // Prevent copying to avoid double-free crashes (Rule of Three)
        Board(const Board&) = delete;
        Board& operator=(const Board&) = delete;

        bool validPosition(int RowNum,int ColumnNum){
            return RowNum>=0 && RowNum<8 && ColumnNum>=0 && ColumnNum<8;
        }
        Piece* get(int RowNum,int ColumnNum);
        bool empty(int RowNum,int ColumnNum);
        bool pathClear(int strtRow,int strtColumn,int finalRow,int finalColumn);
        bool move(int strtRow,int strtColumn,int finalRow,int finalColumn,bool turn);
        bool inCheck(bool white);
        bool isCheckmate(bool white);
        bool isStalemate(bool white);
        bool isKingAlive(bool white);
        void display();
        ~Board();
};

class Pawn : public Piece {
    public:
        Pawn(bool w):Piece(w){}

        char symbol(){ return white?'P':'p'; }

        bool validMove(Board* board,int strtRow,int strtColumn,int finalRow,int finalColumn);
};

class Rook : public Piece {
    public:
        Rook(bool w):Piece(w){}

        char symbol(){ return white?'R':'r'; }

        bool validMove(Board* board,int strtRow,int strtColumn,int finalRow,int finalColumn){
            if(strtRow!=finalRow && strtColumn!=finalColumn) return false;
            return board->pathClear(strtRow,strtColumn,finalRow,finalColumn);
        }
};

class Bishop : public Piece {
    public:
        Bishop(bool w):Piece(w){}

        char symbol(){ return white?'B':'b'; }

        bool validMove(Board* board,int strtRow,int strtColumn,int finalRow,int finalColumn){
            if(abs(finalRow-strtRow)!=abs(finalColumn-strtColumn)) return false;
            return board->pathClear(strtRow,strtColumn,finalRow,finalColumn);
        }
};

class Knight : public Piece {
    public:
        Knight(bool w):Piece(w){}

        char symbol(){ return white?'N' : 'n'; }

        bool validMove(Board*,int strtRow,int strtColumn,int finalRow,int finalColumn){
            int RowNum=abs(finalRow-strtRow);
            int ColumnNum=abs(finalColumn-strtColumn);
            return (RowNum==2&&ColumnNum==1)||(RowNum==1&&ColumnNum==2);
        }
};

class Queen : public Piece {
    public:
        Queen(bool w):Piece(w){}

        char symbol(){ return white?'Q':'q'; }

        bool validMove(Board* board,int strtRow,int strtColumn,int finalRow,int finalColumn){
            if(strtRow==finalRow||strtColumn==finalColumn||abs(finalRow-strtRow)==abs(finalColumn-strtColumn))
                return board->pathClear(strtRow,strtColumn,finalRow,finalColumn);
            return false;
        }
};

class King : public Piece {
    public:
        King(bool w):Piece(w){}

        char symbol(){ return white?'K':'k'; }

        bool validMove(Board*,int strtRow,int strtColumn,int finalRow,int finalColumn){
            return abs(finalRow-strtRow)<=1 && abs(finalColumn-strtColumn)<=1;
        }
};

bool Pawn::validMove(Board* board,int strtRow,int strtColumn,int finalRow,int finalColumn){

    int dir = white ? -1 : 1;

    // move forward
    if(strtColumn==finalColumn && board->empty(finalRow,finalColumn)){
        if(finalRow == strtRow + dir)
            return true;
        // Initial double step logic
        if (((white && strtRow == 6) || (!white && strtRow == 1)) && 
            finalRow == strtRow + (2 * dir) && 
            board->empty(strtRow + dir, strtColumn))
            return true;
    }

    // capture diagonally
    if(abs(finalColumn-strtColumn)==1 && finalRow==strtRow+dir && !board->empty(finalRow,finalColumn)){
        if(board->get(finalRow,finalColumn)->isWhite()!=white)
            return true;
    }

    return false;
}

Board::Board(){
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++)
            grid[i][j]=NULL;

    for(int i=0;i<8;i++){
        grid[6][i]=new Pawn(true);
        grid[1][i]=new Pawn(false);
    }

    grid[7][0]=new Rook(true);
    grid[7][7]=new Rook(true);
    grid[0][0]=new Rook(false);
    grid[0][7]=new Rook(false);

    grid[7][1]=new Knight(true);
    grid[7][6]=new Knight(true);
    grid[0][1]=new Knight(false);
    grid[0][6]=new Knight(false);

    grid[7][2]=new Bishop(true);
    grid[7][5]=new Bishop(true);
    grid[0][2]=new Bishop(false);
    grid[0][5]=new Bishop(false);

    grid[7][3]=new Queen(true);
    grid[0][3]=new Queen(false);

    grid[7][4]=new King(true);
    grid[0][4]=new King(false);
}

Piece* Board::get(int RowNum,int ColumnNum){
    return grid[RowNum][ColumnNum];
}

bool Board::empty(int RowNum,int ColumnNum){
    return grid[RowNum][ColumnNum]==NULL;
}

bool Board::pathClear(int strtRow,int strtColumn,int finalRow,int finalColumn){

    int stepRow=(finalRow-strtRow)==0?0:(finalRow-strtRow)/abs(finalRow-strtRow);
    int stepColumn=(finalColumn-strtColumn)==0?0:(finalColumn-strtColumn)/abs(finalColumn-strtColumn);

    strtRow+=stepRow;
    strtColumn+=stepColumn;

    while(strtRow!=finalRow||strtColumn!=finalColumn){
        if(!empty(strtRow,strtColumn))
            return false;

        strtRow+=stepRow;
        strtColumn+=stepColumn;
    }

    return true;
}

bool Board::move(int strtRow,int strtColumn,int finalRow,int finalColumn,bool turn){

    if(!validPosition(strtRow,strtColumn) || !validPosition(finalRow,finalColumn))
        return false;

    Piece* location_piece = get(strtRow,strtColumn);

    if(!location_piece)
        return false;

    if(location_piece->isWhite()!=turn)
        return false;

    if(get(finalRow,finalColumn) && get(finalRow,finalColumn)->isWhite()==turn)
        return false;

    if(!location_piece->validMove(this,strtRow,strtColumn,finalRow,finalColumn))
        return false;

    Piece* captured = grid[finalRow][finalColumn];
    grid[finalRow][finalColumn]=location_piece;
    grid[strtRow][strtColumn]=NULL;

    if(inCheck(turn)){
        grid[strtRow][strtColumn]=location_piece;
        grid[finalRow][finalColumn]=captured;
        return false;
    }

    delete captured;
    
    // Pawn Promotion: Auto-promote to Queen
    if((location_piece->symbol()=='P' || location_piece->symbol()=='p') && (finalRow==0 || finalRow==7)){
        delete grid[finalRow][finalColumn];
        grid[finalRow][finalColumn] = new Queen(turn);
    }

    return true;
}

bool Board::inCheck(bool white){
    int rowKing = -1, columnKing = -1;

    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            if(grid[i][j] && grid[i][j]->symbol()==(white?'K':'k')){
                rowKing=i; columnKing=j;
            }
        }
    }

    if(rowKing == -1 || columnKing == -1) return false;

    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            if(grid[i][j] && grid[i][j]->isWhite()!=white){
                if(grid[i][j]->validMove(this,i,j,rowKing,columnKing))
                    return true;
            }
        }
    }
    return false;
}

bool Board::isCheckmate(bool white){
    if(!inCheck(white)) return false;

    for(int strtRow=0;strtRow<8;strtRow++){
        for(int strtColumn=0;strtColumn<8;strtColumn++){
            if(grid[strtRow][strtColumn] && grid[strtRow][strtColumn]->isWhite()==white){
                for(int finalRow=0;finalRow<8;finalRow++){
                    for(int finalColumn=0;finalColumn<8;finalColumn++){
                        if(grid[finalRow][finalColumn] && grid[finalRow][finalColumn]->isWhite()==white) continue;

                        if(grid[strtRow][strtColumn]->validMove(this,strtRow,strtColumn,finalRow,finalColumn)){
                            Piece* temp = grid[finalRow][finalColumn];
                            grid[finalRow][finalColumn]=grid[strtRow][strtColumn];
                            grid[strtRow][strtColumn]=NULL;
                            bool stillInCheck = inCheck(white);
                            grid[strtRow][strtColumn]=grid[finalRow][finalColumn];
                            grid[finalRow][finalColumn]=temp;
                            if(!stillInCheck) return false;
                        }
                    }
                }
            }
        }
    }
    return true;
}

bool Board::isStalemate(bool white){
    if(inCheck(white)) return false;

    for(int strtRow=0;strtRow<8;strtRow++){
        for(int strtColumn=0;strtColumn<8;strtColumn++){
            if(grid[strtRow][strtColumn] && grid[strtRow][strtColumn]->isWhite()==white){
                for(int finalRow=0;finalRow<8;finalRow++){
                    for(int finalColumn=0;finalColumn<8;finalColumn++){
                        if(grid[finalRow][finalColumn] && grid[finalRow][finalColumn]->isWhite()==white) continue;

                        if(grid[strtRow][strtColumn]->validMove(this,strtRow,strtColumn,finalRow,finalColumn)){
                            Piece* temp = grid[finalRow][finalColumn];
                            grid[finalRow][finalColumn]=grid[strtRow][strtColumn];
                            grid[strtRow][strtColumn]=NULL;
                            bool stillInCheck = inCheck(white);
                            grid[strtRow][strtColumn]=grid[finalRow][finalColumn];
                            grid[finalRow][finalColumn]=temp;
                            if(!stillInCheck) return false;
                        }
                    }
                }
            }
        }
    }
    return true;
}

bool Board::isKingAlive(bool white){
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            if(grid[i][j] && grid[i][j]->symbol()==(white?'K':'k'))
                return true;
        }
    }
    return false;
}

void Board::display(){
    cout << "\nUPPERCASE LETTERS = WHITE PIECES\nlowercase letters = black pieces\n\n";
    cout << "   a b c d e f g h\n";
    for(int i=0;i<8;i++){
        cout << 8-i << "  ";
        for(int j=0;j<8;j++){
            if(grid[i][j])
                cout << grid[i][j]->symbol() << " ";
            else
                cout << ". ";
        }
        cout << " " << 8-i;
        cout << endl;
    }
    cout << "   a b c d e f g h\n";
}

Board::~Board(){
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++)
            delete grid[i][j];
}

int main(){
    Board game;
    bool whiteTurn = true;
    while(true){
        game.display();
        cout << (whiteTurn ? "White" : "Black") << " move\n";
        cout << "Enter move (e.g. 'e2e4') or 'exit': ";
        string input;
        cin >> input;
        
        if(!cin || input == "exit")
            break;

        if(input.length() != 4){
            cout << "Invalid format. Use standard notation like 'e2e4'.\n";
            continue;
        }

        int strtRow, strtColumn, finalRow, finalColumn;
        try {
            // Parse algebraic notation (e.g., "e2" -> col 'e', row '2')
            // Columns: 'a'->0, 'b'->1 ... 'h'->7
            // Rows: '1'->7, '2'->6 ... '8'->0
            
            strtColumn = (input[0] >= 'a' ? input[0] - 'a' : input[0] - 'A');
            strtRow = 8 - (input[1] - '0');
            
            finalColumn = (input[2] >= 'a' ? input[2] - 'a' : input[2] - 'A');
            finalRow = 8 - (input[3] - '0');

            // Basic validation before passing to board
            if(strtColumn < 0 || strtColumn > 7 || strtRow < 0 || strtRow > 7 ||
               finalColumn < 0 || finalColumn > 7 || finalRow < 0 || finalRow > 7) {
                throw 1;
            }

        } catch (...) {
            cout << "Invalid coordinates.\n";
            cin.clear();
            continue;
        }

        if(game.move(strtRow, strtColumn, finalRow, finalColumn, whiteTurn)){
            if(!game.isKingAlive(!whiteTurn)){
                game.display();
                cout << (whiteTurn ? "White" : "Black") << " wins! King captured.\n";
                break;
            }
            if(game.inCheck(!whiteTurn)){
                cout << "Check!\n";
                if(game.isCheckmate(!whiteTurn)){
                    game.display();
                    cout << "Checkmate! " << (whiteTurn ? "White" : "Black") << " wins.\n";
                    break;
                }
            }
            else{
                if(game.isStalemate(!whiteTurn)){
                    game.display();
                    cout << "Stalemate! It is a draw.\n";
                    break;
                }
            }
            whiteTurn = !whiteTurn;
        }
        else
            cout << "Invalid move\n";
    }
    return 0;
}
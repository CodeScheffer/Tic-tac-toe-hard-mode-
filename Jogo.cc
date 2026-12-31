#include<iostream>
#include<cmath>
#include<vector>
#include<string>

using namespace std;

class SmallBoard{ //  The Small board of the tic-tac-toe game
private:
    vector<vector<int>> grid; // 0=empyty, 1=X, 2=O
    int winner; //0 = Nobody, 1 = X, 2 = O; 3=draw
public:
    SmallBoard(){
        grid = vector<vector<int>>(3, vector<int>(3,0));
        winner = 0;
    }
    void print(){ // show the small board
        for(int i = 0;i<3; ++i){
            for(int j =0;j<3;++j){
                if(grid[i][j] == 0) cout << ".";
                else if(grid[i][j] == 1) cout << "X";
                else cout << "O";
                cout << " ";
            }
            cout << endl;
        }
    }
    void printRow(int row){
        for(int j = 0; j < 3; ++j){
            if(grid[row][j] == 0) cout << ".";
            else if(grid[row][j] == 1) cout << "X";
            else cout << "O";
            cout << " ";
        }
    }
    void checkWInner(){// Verify if someone won this board
        for(int i=0; i < 3; ++i){
            if(grid[i][0] != 0 && grid[i][0] == grid[i][1] && grid[i][1] == grid[i][2]){
                winner = grid[i][0];
                return; // verify rows
            }
            if(grid[0][i] != 0 && grid[0][i] == grid[1][i] && grid[1][i]== grid[2][i]){
                winner = grid[0][i];
                return; // verify columns
            }
        }

        if(grid[0][0] !=0 && grid[0][0] == grid[1][1] && grid[1][1] == grid[2][2]){
            winner = grid[0][0];
            return; // verify diagonals
        }
        if(grid[0][2] !=0 && grid[0][2] == grid[1][1] && grid[1][1] == grid[2][0]){
            winner = grid[0][2];
            return; //verify diagonals
        }

        bool full = true;
        for(int i = 0; i < 3; ++i){
            for(int j = 0; j < 3; ++j){
                if(grid[i][j] ==0) full = false;
            }
        }
        if(full) winner = 3; // draw
    }

    int getWinner(){
        return winner;
    }
    bool makeMove(int row, int col, int player){
        if(grid[row][col] != 0) return false; // occupied positions
        if(winner != 0) return false; // No available board

        grid[row][col] = player; // 1 = X, 2=O
        checkWInner();
        return true;
    }
};

class BigBoard{ //  Big board eith 9 positions
private:
    vector<vector<SmallBoard>> boards; // 3x3 small boards
    int winner;
    int currentPlayer; // 1 = X, and 2=O
    int nextBoardRow; // which board must to play
    int nextBoardCol;

public:
    BigBoard(){
        boards = vector<vector<SmallBoard>>(3, vector<SmallBoard>(3));
        winner = 0;
        currentPlayer = 1; // X starts
        nextBoardRow = -1; // First move can be anywhere
        nextBoardCol = -1;
    }

    bool canPlayhere(int big_row, int big_col){
        if(nextBoardRow == -1) return true; // first move or full board
        return(big_row == nextBoardRow && big_col == nextBoardCol);
    }

    bool play(int big_row, int big_col, int small_row, int small_col){ // make the move and update the bext board
        if(!canPlayhere(big_row, big_col)){
            cout << "You must to play in the board (" << nextBoardRow << "," << nextBoardCol << ")!" << endl;
            return false;
        }
        if(makeMove(big_row, big_col, small_row, small_col, currentPlayer)){
            nextBoardRow = small_row; // define the next board based on the last move
            nextBoardCol = small_col;
            if(boards[nextBoardRow][nextBoardCol].getWinner() != 0){
                nextBoardRow = -1;
                nextBoardCol = -1;
                cout << "Full Board, you can chose where wanna play! " << endl;
            }
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
            return true;
        }
        return false;
    }

    void print(){
        for(int big_row = 0; big_row < 3; ++big_row){ // for each row of the big board
            for(int small_row = 0; small_row < 3; ++small_row){//For each row of the small board
                for(int big_col = 0; big_col < 3; ++big_col){// for each column of the big board
                 boards[big_row][big_col].printRow(small_row);
                 if(big_col < 2) cout << "| "; // vertical spacer
                }
                cout << endl;
            }
            if(big_row < 2) cout << "---------+--------+---------" << endl; // horizontal spacer
        }
    }
    bool makeMove(int big_row, int big_col, int small_row, int small_col, int player){
        return boards[big_row][big_col].makeMove(small_row, small_col, player);
    }
    void checkGameWinner(){ // verufy if someone won the whole game
        int bigGrid[3][3]; // create the matix for who won the small board
        for(int i = 0; i < 3; ++i){
            for(int j = 0; j < 3; ++j){
                bigGrid[i][j] = boards[i][j].getWinner();
            }
        }
        for(int i =0; i < 3; ++i){
            if(bigGrid[i][0] != 0 && bigGrid[i][0] != 3 && bigGrid[i][0] == bigGrid[i][1] && bigGrid[i][1] == bigGrid[i][2]){
                winner = bigGrid[i][0]; // verify rows
                return;
            }
            if(bigGrid[0][i] != 0 && bigGrid[0][i] != 3 && bigGrid[0][i] == bigGrid[1][i] && bigGrid[1][i] == bigGrid[2][i]){
                winner = bigGrid[0][i]; // verify comun
                return;
            }
        }
        if(bigGrid[0][0] != 0 && bigGrid[0][0] != 3 && bigGrid[0][0] == bigGrid[1][1] && bigGrid[1][1] == bigGrid[2][2]){
            winner = bigGrid[0][0];
            return;
        }
        if(bigGrid[0][2] != 0 && bigGrid[0][2] != 3 && bigGrid[0][2] == bigGrid[1][1] && bigGrid[1][1] == bigGrid[2][0]){
            winner = bigGrid[0][2];
            return;
        }
    }
    int getWinner(){
        return winner;
    }

    void playGame(){
        int big_row, big_col, small_row, small_col;

        while(winner == 0){
            system("clear");
            print();

            cout << "\n=== Player " << (currentPlayer == 1 ? "X" : "O") << "===" << endl;

            if(nextBoardRow == -1){
                cout << "Chooose any board!" << endl;
                cout << "Big board (Row and Column): ";
                cin >> big_row >> big_col;
            } else{
                big_row = nextBoardRow;
                big_col = nextBoardCol;
                cout << "You must to play at board (" << nextBoardRow << "," << nextBoardCol << ")" << endl;
            }



            cout << "Position in the small board (Row and Column): ";
            cin >> small_row >> small_col;

            if(play(big_row, big_col, small_row, small_col)){
                checkGameWinner();
            } else{
                cout << "Invalid move! press ENTER...";
                cin.ignore();
                cin.get();
            }
        }
        system("clear");
        print();
        cout << "\n PLayer " << (winner == 1 ? "X": "O") << "Won the match!" << endl;
        }
};


int main(){

    BigBoard teste;
    teste.playGame();

    return 0;
}

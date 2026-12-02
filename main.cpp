#include <iostream>
using namespace std;

char arr2D[9][9];


void initializeboard() {
    for (int row = 0; row < 8; row++) { //NUMBERS K LEAY
        arr2D[row][0] = '40' + row + 1;
    }


    for (int row = 0; row < 8; row++) { //ALL DOTS K LEAY
        for (int col = 1; col < 9; col++) {
            arr2D[row][col] = '.';
        }
    }


    for (int j = 0; j < 9; j++) {      //ALPHABETS PRINT KRNY K LEAY
        if (j == 0) {
            arr2D[8][j] = ' ';
        } else {
            arr2D[8][j] = 'a' + j - 1;
        }
    }

    for (int col = 1; col < 9; col++) {  // PAWNS K LEAY
        arr2D[6][col] = 'P';
        arr2D[1][col] = 'p';
    }
    for (int col = 0; col <= 8; col++) { // REMAINING MEMBERS KO PRINT K LEAY
        if (col == 1 || col == 8) {
            arr2D[7][col] = 'R';
            arr2D[0][col] = 'r';
        } else if (col == 2 || col == 7) {
            arr2D[7][col] = 'N';
            arr2D[0][col] = 'n';
        } else if (col == 3 || col == 6) {
            arr2D[7][col] = 'B';
            arr2D[0][col] = 'b';
        } else if (col == 4) {
            arr2D[7][col] = 'Q';
            arr2D[0][col] = 'q';
        } else if (col == 5) {
            arr2D[7][col] = 'K';
            arr2D[0][col] = 'k';
        }
    }
}

void printBoard() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cout << '\t' << arr2D[i][j];
        }
        cout << endl;
    }
}

void move_input() {
    int row_input, row_output;
    char col_input, col_output;
    cout<<"Enter row and col num you want to change for input and output e.g(e8 e6)"<<endl;
    cin>>col_input>>row_input>>col_output>>row_output;
    int col_i=col_input-'a';//col num k leay input wli
    int col_o=col_output-'a';//col num k leay output wli
    arr2D[row_output-1][col_o+1]=arr2D[row_input-1][col_i+1];
    cout << arr2D[row_output - 1][col_o + 1] << endl;
    arr2D[row_input - 1][col_i + 1] = '.';
}


void pieceMove() {
}


int main() {
    cout<<"WELCOME TO CHESS:"<<endl;
    initializeboard();
    printBoard();
    move_input();
    printBoard();
    return 0;



}

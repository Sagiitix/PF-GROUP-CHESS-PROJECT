#include <iostream>
using namespace std;
void board() {
    char arr2D[9][9];
    for (int row = 0; row < 8; row++) {
        arr2D[row][0] = '40' + row + 1;
    }


    for (int row = 0; row < 8; row++) {
        for (int col = 1; col < 9; col++) {
            arr2D[row][col] = '.';
        }
    }


    for (int j = 0; j < 9; j++) {
        if (j == 0) {
            arr2D[8][j] = ' ';
        } else {
            arr2D[8][j] = 'a' + j - 1;
        }
    }

    for (int col = 1; col < 9; col++) {
        arr2D[6][col] = 'P';
        arr2D[1][col] = 'p';
    }
    for (int col = 0; col <= 8; col++) {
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


    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cout << '\t' << arr2D[i][j];
        }
        cout << endl;
    }
}


int main() {
    cout<<"HELLO"
    <<" to a new Project"<<endl;
    cout<<"hello again"<<endl;
    cout << "Testing";
    cout<<"BHAI AB MJY B KAAM KRN DYY ";
    board();
    return 0;
    cout << "Helloooo" << endl;


}

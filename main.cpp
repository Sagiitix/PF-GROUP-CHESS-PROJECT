#include <iostream>
#include <cstdlib>
using namespace std;

char arr2D[9][9];

void printBoard() {    //Full boaard k leay
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cout << '\t' << arr2D[i][j];
        }
        cout << endl;
    }
}


void dots() {
    for (int row = 0; row < 8; row++) { //ALL DOTS K LEAY
        for (int col = 1; col < 9; col++) {
            arr2D[row][col] = '.';
        }
    }
}
void alphabets() {
    for (int j = 0; j < 9; j++) {      //ALPHABETS PRINT KRNY K LEAY
        if (j == 0) {
            arr2D[8][j] = ' ';
        } else {
            arr2D[8][j] = 'a' + j - 1;
        }
    }

}
void printPawns() {
    for (int col = 1; col < 9; col++) {  // PAWNS K LEAY
        arr2D[6][col] = 'P';
        arr2D[1][col] = 'p';
    }
}
void remainingKeys() {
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
void numbers1() {
    for (int row = 0; row < 8; row++) {
        //NUMBERS K LEAY
        arr2D[row][0] = '8' - row;
    }
}

void initializeboard() {
    numbers1();
    dots();
    alphabets();
    printPawns();
    remainingKeys();
    printBoard();

}

bool clearPath(int rowInput, int colInput, int rowOutput, int colOutput) {
    int rowStep = 0; // ye vertical deal karta
    int colStep = 0; // ye horizontal and together diagnol

    if (rowOutput > rowInput) {
        rowStep = 1; // basically ye dekhta in what direction to move, neg or pos
    } else {
        rowStep = -1;
    }

    if (colOutput > colInput) {
        colStep = 1; // same as before just in left or right
    } else {
        colStep = -1;
    }

    int moveRow = rowStep + rowInput; // initializing the vertical movement
    int moveCol = colStep + colInput; // initializing the horizontal movement
    while (moveRow != rowOutput || moveCol != colOutput) {
        if (arr2D[moveRow][moveCol] != '.') {
            return false; // dekhta ha k agar kahi per koi piece ajai to ruk jai
        }

        moveRow += rowStep; // continuouslly moves in +ve or -ve direction till a piece or end of board is reached
        moveCol += colStep; // upar wali line dubarah parh lo ^_^
    }

    return true;
}


bool validMovementCheck(int& rowInput, int& rowOutput, int& colInput, int& colOutput) {//hasaan added ampersand
    char piece = arr2D[rowInput][colInput]; // current piece capture kr raha
    if (piece == '.') {
        cout << "Invalid input" << endl;
        return false;
    }
    char destination = arr2D[rowOutput][colOutput]; //destination as the name suggests //Output name rkhna chaiey wsay tu

    if (rowInput == rowOutput && colInput == colOutput) {
        return false;
    }

    if (destination != '.') {
        return false;
    }
    int moveRow = (rowOutput - rowInput); // basically used to check how much the piece will move
    int moveCol = abs(colOutput - colInput); //abs neg ko correct kr ly gha

    //pawn
    if (piece == 'p' || piece == 'P') {
        int direction=0; // hasaan done it 0
        int startingRow=0;

        if (piece == 'P') {// numbering is wrong for pawn white and black
            direction = -1;// hasaan changes it direction is from top 8 to below 1
            startingRow = 6;
        } else {
            direction = 1;
            startingRow = 1;
        }
        if (moveCol == 0 && moveRow == direction && destination == '.') // ye single stepping k liye ha
        {
            return true;
        }

        if (moveCol == 1 && moveRow == direction && destination != '.') //ye capture k liye ha
        {
            return true;
        }

        if (moveCol == 0 && rowInput == startingRow && moveRow == 2 * direction && destination == '.' &&
            arr2D[rowInput + direction][colInput] == '.') {
            return true;
        }
        return false;
    }

    //knight

    if (piece == 'N' || piece == 'n') {
        if (moveRow == 1 && moveCol == 2 || moveRow == 2 && moveCol == 1) {
            return true;
        }
        return false;
    }

    //Rookk
    if (piece == 'R' || piece == 'r') {
        if (moveRow == 0 || moveCol == 0) {
            return clearPath(rowInput, colInput, rowOutput, colOutput);
        }
        return false;
    }

    //Bishop
    if (piece == 'B' || piece == 'b') {
        if (moveRow == moveCol) {
            return clearPath(rowInput, colInput, rowOutput, colOutput);
        }
        return false;
    }


    //Queen
    if (piece == 'Q' || piece == 'q') {
        if (moveRow == 0 || moveCol == 0 || moveRow == moveCol) {
            return clearPath(rowInput, colInput, rowOutput, colOutput);
        }

        return false;
    }

    //King
    if (piece == 'K' || piece == 'k') {
        if (moveRow <= 1 && moveCol <= 1) {
            return true;
        }
        return false;
    }
    return false;
}


void move_input() {
    int row_input, row_output;
    char col_input, col_output;
    bool turnWhite=true; //white turn k leay firstly
    while (true) {
        if (turnWhite) {
            cout << "It's white turn" << endl;
        }
        else {
            cout<<"It's black turn"<<endl;
        }
        cout<<"Enter row and col num you want to change for input and output e.g(e8 e6) and x for exit"<<endl;
        cin>>col_input;
        if (col_input=='x'||col_input=='X') {
            break;
        }
        cin>>row_input>>col_output>>row_output;
        if (col_input<'a'||col_input>'h'||col_output<'a'||col_output>'h'||row_input<1 || row_input>8||row_output<1 || row_output>8) {
            cout<<"invalid input hy"<<endl;
            continue;
        }
        int col_i=col_input-'a'+1;//col num k leay input wli
        int col_o=col_output-'a'+1;//col num k leay output wli
        int row_i=8-row_input;
        int row_o=8-row_output;
        char piece=arr2D[row_i][col_i];
        if (piece=='.') {
            cout<<"empty wly hyy"<<endl;
            continue;
        }

        if (turnWhite&& (piece<'A'||piece>'Z')) {
            cout<<"Not yourr piece" << endl;
            continue;
        }
        if (!turnWhite && (piece<'a'||piece>'z')) {
            cout<<"not your piece" << endl;
            continue;
        }

        if (!validMovementCheck(row_i, row_o, col_i, col_o)) {
            cout << "Invalid movement!" << endl;
            continue;
        }


        arr2D[row_o][col_o]=piece;
        arr2D[row_i][col_i]='.';
        printBoard();//new one k leay
        turnWhite=!turnWhite;//black turn k leay
    }
}



int main() {
    cout<<"WELCOME TO OUR CHESS:"<<endl;
    initializeboard();
    move_input();
    return 0;



}

#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>
using namespace std;

struct undoMoves {
    int rowIn;
    int colIn;
    int rowOut;
    int colOut;
    char movePiece;
    char capturePiece;
    bool previousMove;
};
undoMoves history[10000];
int moveCount = 0;


bool findKing(bool kingWhite, int &kingRow, int &kingCol);
bool legalMoveCheck(int kingRow, int kingCol, bool whiteKing);
bool clearPath(int rowInput, int colInput, int rowOutput, int colOutput);
bool validMovementCheck(int rowInput, int rowOutput, int colInput, int colOutput);
void checkKing(bool whiteKing);
bool checkGameStatus(bool turnWhite);
void promotePawn(int row, int col, bool white);

bool castlePossibility(bool white, bool kingSide);

void castle(bool white, bool kingSide);

void loadFile(bool &white);

void saveFile(bool white);


bool kingMovedWhite = false;
bool kingMovedBlack = false;
bool rookMovedWhiteleft = false;
bool rookMovedWhiteRight = false;
bool rookMovedBlackLeft = false;
bool rookMovedBlackRight = false;

char arr2D[9] [9];
void printBoard() {    //Full boaard k leay
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cout << '\t' << arr2D[i][j];
        }
        cout <<endl;
        cout << endl;
    }}

void dots() {
    for (int row = 0; row < 8; row++) { //ALL DOTS K LEAY
        for (int col = 1; col < 9; col++) {
            arr2D[row][col] = '.';
        }}}


void alphabets() {
    for(int j = 0; j < 9; j++) {      //ALPHABETS PRINT KRNY K LEAY
        if (j == 0) {
            arr2D[8][j] = ' ';
        }
        else {
            arr2D[8][j] = 'a' + j - 1;
        }}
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
            arr2D[0][col] = 'n';} else if (col == 3 || col == 6) {

                arr2D[7][col] = 'B';

             arr2D[0][col] = 'b';
        }
        else if (col == 4) {
            arr2D[7][col] = 'Q';
            arr2D[0][col] = 'q';

        } else if (col == 5) {

            arr2D[7][col] = 'K';
            arr2D[0][col] = 'k';
        }}}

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

void help() {
    cout<<endl<<"========== CHESS HELP =========="<<endl;
    cout<<"For input and output e.g(e8 e6)"<<endl;
    cout << "(U or u) undo- Undo the previous move"<<endl;
    cout << "(S or s) save- Save the current game"<<endl;
    // cout << "resign- Give up and end the game"<<endl;
    cout << "(H or h) help- Show instructions"<<endl;
    cout << "(x or X) exit- Return to the main menu"<<endl;
    cout << "================================"<<endl;
}

void resetGame() {
    moveCount = 0;
    kingMovedWhite = false;
    kingMovedBlack = false;
    rookMovedWhiteleft = false;
    rookMovedWhiteRight = false;
    rookMovedBlackLeft = false;
    rookMovedBlackRight = false;
    initializeboard();
}

void undoMove(bool& turnWhite) {
    if (moveCount==0) {
        cout << "No moves to undo!" << endl;
        return;
    }
    moveCount--;
    undoMoves lastMove= history[moveCount];

    arr2D[lastMove.rowIn][lastMove.colIn] = lastMove.movePiece;

    arr2D[lastMove.rowOut][lastMove.colOut] = lastMove.capturePiece;

    turnWhite = lastMove.previousMove;

    printBoard();
}

void move_input() {
    int row_input, row_output;
    char col_input, col_output;
    bool turnWhite = true; //white turn k leay firstly

    while (true) {
        cout <<
                "Enter row and col num you want to change for input and output e.g(e8 e6), x for exit, s for save and L for load\nand u for undo and Z for help"
                << endl;
        if (turnWhite) {
            cout << "It's white turn" << endl;
        } else {
            cout << "It's black turn" << endl;
        }


        cin >> col_input;

        if (col_input == 'x' || col_input == 'X') {
            break;
        }

        //added save file option (Might change later)
        if (col_input == 's' || col_input == 'S') {
            saveFile(turnWhite);
            continue;
        }

        if (col_input == 'l' || col_input == 'L') {
            loadFile(turnWhite);
            printBoard();
            continue;
        }
        if(col_input == 'u'|| col_input =='U') {
            undoMove(turnWhite);
            continue;
        }

        if (col_input == 'z' || col_input == 'z') {
            help();
            continue;
        }


        if (!(cin >> row_input >> col_output >> row_output)) {
            cout << "Invalid input!" << endl;
            break;
        }

        if (col_input < 'a' || col_input > 'h' || col_output < 'a' || col_output > 'h' || row_input < 1 || row_input > 8 || row_output < 1 || row_output > 8) {
            cout << "invalid input hy" << endl;
            continue;
        }

        int col_i = col_input - 'a' + 1;
        int col_o = col_output - 'a' + 1;
        int row_i = 8 - row_input;
        int row_o = 8 - row_output;

        char piece = arr2D[row_i][col_i];

        bool side;
        if (piece == 'K' && row_i == 7 && row_o == 7 && (col_o == 7 || col_o == 3)) {
            if (col_o == 7) {
                side = true;
            } else {
                side = false;
            }
            if (castlePossibility(true, side)) {
                castle(true, side);
                printBoard();
                turnWhite = !turnWhite;
                continue;
            }
        }


        if (piece == 'k' && row_i == 0 && row_o == 0 && (col_o == 7 || col_o == 3)) {
            if (col_o == 7) {
                side = true;
            } else {
                side = false;
            }
            if (castlePossibility(false, side)) {
                castle(false, side);
                printBoard();
                turnWhite = !turnWhite;
                continue ;
            }

        }

        if (piece == '.') {
            cout << "empty wly hyy" << endl;
            continue;
        }

        if (turnWhite && (piece < 'A' || piece > 'Z')) {
            cout << "Not yourr piece" << endl;
            continue;
        }

        if (!turnWhite && (piece < 'a' || piece > 'z')) {
            cout << "not your piece" << endl;
            continue;
        }

        if (!validMovementCheck(row_i, row_o, col_i, col_o)) {
            cout << "Invalid movement!" << endl;
            continue;
        }
        
        history[moveCount].rowIn = row_i;
        history[moveCount].colIn = col_i;

        history[moveCount].rowOut = row_o;
        history[moveCount].colOut = col_o;

        history[moveCount].movePiece = piece;
        history[moveCount].capturePiece = arr2D[row_o][col_o];

        history[moveCount].previousMove = turnWhite;

        moveCount++;

        arr2D[row_o][col_o] = piece; //output pr required poece k leay
        arr2D[row_i][col_i] = '.'; //input pr . k leay

        //Pawn promotion
        if (piece == 'P' && row_o == 0) {
            promotePawn(row_o, col_o, true);
        }

        if (piece == 'p' && row_o == 7) {
            promotePawn(row_o, col_o, false);
        }


        // dekh raha ha k king check mei ha k nai
        // checkKing(true);
        // checkKing(false);
        checkKing(!turnWhite);//opponent k leay white ko black sy
        printBoard();
        turnWhite = !turnWhite;
        // checkGameStatus(turnWhite);


        if (checkGameStatus(turnWhite)) {
            break;
        }
    }
}


bool clearPath(int rowInput, int colInput, int rowOutput, int colOutput) {
    int rowStep = 0; // ye vertical deal karta
    int colStep = 0; // ye horizontal and together diagnol

    if (rowOutput > rowInput) {
        rowStep = 1;
    } else if (rowOutput < rowInput) {
        rowStep = -1;
    }
    else {
        rowStep = 0;
    }

    if (colOutput>colInput) {
        colStep = 1;
    }
    else if (colOutput< colInput) {
        colStep = -1;
    } else {
        colStep = 0;
    }

    int moveRow = rowStep + rowInput;
    int moveCol = colStep + colInput;

    while (moveRow != rowOutput || moveCol != colOutput) {
        if (arr2D[moveRow][moveCol] != '.') {
            return false;
        }

        moveRow += rowStep;
        moveCol += colStep;
    }

    return true;
}

bool validMovementCheck(int rowInput, int rowOutput, int colInput, int colOutput) {
    char piece= arr2D[rowInput][colInput];

    if (piece =='.') {
        cout <<"Invalid input" << endl;
        return false;
    }

    char destination = arr2D[rowOutput][colOutput];
    if (destination == 'K' || destination == 'k') {
        return false;
    }
    if (rowInput == rowOutput && colInput == colOutput) {
        return false;
    }

    bool whitePiece = (piece >= 'A' && piece <= 'Z'); // Prevent capturing ourr own piece
    bool destinationWhite = (destination >= 'A' && destination <= 'Z');

    if (destination != '.'){
        if (whitePiece == destinationWhite) {
            return false;
        }}

    int moveRow = (rowOutput - rowInput);
    int moveCol = abs(colOutput - colInput);

    //pawn
    if (piece == 'p'||piece == 'P') {
        int direction = 0; //hasaan initialize it
        int startingRow = 0;

        if (piece == 'P') {
            direction = -1; // upar janay k liye
            startingRow = 6; // ider iski inital position ha
        } else {
        direction = 1; // black k liye k voh neechay jai
        startingRow = 1; // ider black k pawn row mei ha
        }

        if (moveCol == 0 && moveRow == direction && destination == '.') {
            return true;   //one step k leayy
        }

        if (moveCol == 1 && moveRow == direction && destination != '.') {
            return true;
        }

        if (moveCol == 0 && rowInput == startingRow && moveRow == 2 * direction && destination == '.' && arr2D[rowInput + direction][colInput] == '.') {
            return true;}// first time may 2 moves krny k leayy

        return false;
    }

    //knight
    if (piece == 'N' || piece == 'n') {
        if ((abs(moveRow) == 1 && moveCol == 2) || (abs(moveRow) == 2 && moveCol == 1)) {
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
        if (abs(moveRow) == moveCol) {
            return clearPath(rowInput, colInput, rowOutput, colOutput);
        }
        return false;
    }

    //Queen
    if (piece == 'Q' || piece == 'q') {
        if (moveRow == 0 || moveCol == 0 || abs(moveRow) == moveCol) {
            return clearPath(rowInput, colInput, rowOutput, colOutput);
        }
        return false;
    }

    //King
    if (piece == 'K' || piece == 'k') {
        if (abs(moveRow) <= 1 && moveCol <= 1) {
            return true;
        }
        return false;
    }

    return false;
}

//
// bool findKing(bool kingWhite, int &kingRow, int &kingCol);
//
// bool legalMoveCheck(int kingRow, int kingCol, bool whiteKing);
//



bool findKing(bool kingWhite, int &kingRow, int &kingCol) {
    char kingType;
    if (kingWhite == true) {
        kingType = 'K';
    } else {
        kingType = 'k';
    }
    for (int i = 0; i < 8; i++) { //change huwa h
        for (int j = 1; j <9; j++) {
            if (arr2D[i][j]== kingType) {
                kingRow =i;
                kingCol=j;
                return true;
            }}}

    return false;
}


bool legalMoveCheck(int kingRow, int kingCol, bool whiteKing) {
    for (int rowInput = 0; rowInput < 8; rowInput++) { //might be a issue of 9
        for (int colInput = 1; colInput <9; colInput++) {
            char piece=arr2D[rowInput][colInput];
            if (piece == '.') {
                continue;
            }
            bool pieceWhite(piece>='A'&& piece<='Z');
            if (pieceWhite == whiteKing) { //change kia ha
                continue;
            }
            //pawn
            if (piece =='p') {
                if (kingRow-rowInput== 1 &&  abs(kingCol - colInput) == 1)
                    return true;
            }
            if (piece == 'P') {
                if (kingRow - rowInput == -1 && abs(kingCol - colInput) == 1)
                    return true;
            }

            // Knight
            if (piece == 'n' || piece == 'N') {
                if ((abs(kingRow - rowInput) == 2 && abs(kingCol - colInput) == 1) || (
                        abs(kingRow - rowInput) == 1 && abs(kingCol - colInput) == 2))
                    return true;
            }

            // Rook
            if (piece == 'r' || piece == 'R') {
                if ((kingRow == rowInput || kingCol == colInput) && clearPath(rowInput, colInput, kingRow, kingCol))
                    return true;
            }

            // Bishop
            if (piece == 'b' || piece== 'B') {
                if (abs(kingRow - rowInput) == abs(kingCol - colInput) && clearPath(
                        rowInput, colInput, kingRow, kingCol))
                    return true;
            }


             // Queen
            if (piece == 'q' || piece == 'Q') {
                if ((kingRow == rowInput || kingCol == colInput || abs(kingRow - rowInput) == abs(kingCol - colInput))
                    && clearPath(rowInput, colInput, kingRow, kingCol))
                    return true;
            }

            // King
            if (piece == 'k' || piece == 'K') {
                if (abs(kingRow - rowInput) <= 1 && abs(kingCol - colInput) <= 1)
                    return true;
            }}
    }
    return false;
}

void checkKing(bool whiteKing) {
    int kingRow, kingCol;
    if (findKing(whiteKing, kingRow, kingCol)) {
        if (legalMoveCheck(kingRow, kingCol, whiteKing)) {
            if (whiteKing) {
                cout << "White is in check!!!" << endl;
            } else {
                cout << "Black is in check!!!" << endl;
            }}
    }
}



bool checkGameStatus(bool turnWhite) {
    int kingRow, kingCol;   //current king

    if (!findKing(turnWhite, kingRow, kingCol)) {
        cout << "King not found!" << endl;
        return false;
    }//

    bool kingInCheck = legalMoveCheck(kingRow, kingCol, turnWhite);

    bool LegalMove = false;
    cout << "Possible moves are:" << endl;
    // desired pieces target krny k leay
    for (int rowInput = 0; rowInput < 8; rowInput++) {
        for (int colInput = 1; colInput < 9; colInput++) {
            char piece = arr2D[rowInput][colInput];
            bool pieceWhite(piece >= 'A' && piece <= 'Z');

            if (piece == '.') {
                continue;
            }

            if (pieceWhite != turnWhite) {
                continue;
            }

            //Generate possible moves for piece
            for (int row_out = 0; row_out < 8; row_out++) {
                for (int col_out = 1; col_out < 9; col_out++) {

                    //Check movement is valid?
                    if (validMovementCheck(rowInput, row_out, colInput, col_out)) {

                        //Temporarily make the move
                        char destination = arr2D[row_out][col_out];
                        // if (destination == 'K' || destination == 'k') {
                        //     return false;
                        // }

                        arr2D[row_out][col_out] = piece;
                        arr2D[rowInput][colInput] = '.';


                        int newKingRow, newKingCol;//turn k baad king k leay safety check
                        bool kingFound = findKing(turnWhite, newKingRow, newKingCol);

                        //Check whether king is attacked
                        bool kingAttacked = true;

                        if (kingFound) {
                            kingAttacked = legalMoveCheck(newKingRow, newKingCol, turnWhite);
                        }


                        if (kingFound && kingAttacked == false) {
                            LegalMove = true;
                            cout << char('a' + colInput - 1) << 8 - rowInput << " >> ";
                            cout << char('a' + col_out - 1) << 8 - row_out << " "<<" ||";
                        }

                        //Restore original board
                        arr2D[rowInput][colInput] = piece;
                        arr2D[row_out][col_out] = destination;


                    }
                }


            }


        }


    }

    //checkmate, stalemate, or continue
    if (LegalMove == false && kingInCheck == true) {
        cout << "CHECKMATE:" << endl;

        if (turnWhite == true)
            cout << "Black wins" << endl;
        else
            cout << "White wins" << endl;


        return true;
    }

    else if (LegalMove == false && kingInCheck == false) {
        cout << "Stalemate game is draw." << endl;
        return true;
    }

    else {
        cout << "Game continues" << endl;
        return false;
    }
}


bool castlePossibility(bool white, bool kingSide) {
    if (white && kingMovedWhite) {
        return false;
    }
    if (!white && kingMovedBlack) {
        return false;
    }
    if (white && rookMovedWhiteleft && kingSide) {
        return false;
    }


    if (!white && rookMovedBlackLeft && !kingSide) {
        return false;
    }

    if (white && rookMovedWhiteRight && kingSide) {
        return false;
    }

    if (!white && rookMovedBlackRight && !kingSide) {
        return false;
    }

    char kingType, rookType;
    if (white) {
        kingType = 'K';
        rookType = 'R';
    } else {
        kingType = 'k';
        rookType = 'r';
    }


    int rookCol;
    if (kingSide) {
        rookCol = 8;
    } else {
        rookCol = 1;
    }


    int row;
    if (white) {
        row = 7;
    } else {
        row = 0;
    }

    if (kingSide) {
        if (arr2D[row][6] != '.' || arr2D[row][7] != '.') {
            return false;
        }
    } else {
        if (arr2D[row][2] != '.' || arr2D[row][3] != '.' || arr2D[row][4] != '.') {
            return false;
        }
    }

    if (arr2D[row][5] != kingType || arr2D[row][rookCol] != rookType) {
        return false;
    }


    if (legalMoveCheck(row, 5, white)) {
        return false;
    }
}


void castle(bool white, bool kingSide) {
    int row;
    if (white) {
        row = 7;
    } else {
        row = 0;
    }

    if (kingSide) {
        arr2D[row][6] = 'K';
        arr2D[row][5] = 'R';
        arr2D[row][4] = '.';
        arr2D[row][8] = '.';
    } else {
        arr2D[row][3] = 'k';
        arr2D[row][4] = 'r';
        arr2D[row][5] = '.';
        arr2D[row][1] = '.';
    }
    if (white) {
        kingMovedWhite = true;
        if (kingSide)
            rookMovedWhiteRight = true;
        else
            rookMovedWhiteleft = true;
    } else {
        kingMovedBlack = true;
        if (kingSide) {
            rookMovedBlackRight = true;
        } else {
            rookMovedBlackLeft = true;
        }
    }
}


void promotePawn(int row, int col, bool white) {
    char choice;
    cout << " Choose the piece you wish to promote: " << endl;
    cout << "Q (Queen) or R (Rook) or B (Bishop), N (Knight)" << endl;
    cin >> choice;
    if (choice >= 'a' && choice <= 'z') {
        choice = choice - 32;
    }
    while (choice != 'Q' && choice != 'R' && choice != 'B' && choice != 'N') {
        cout << "Invalid Choice, please re-enter, Q or R or B or N" << endl;
        cin >> choice;
    }
    if (white) {
        arr2D[row][col] = choice;
    } else {
        arr2D[row][col] = choice + 32;
    }
}


void saveFile(bool white) {
    ofstream outFile("SaveFile.txt");
    if (!outFile) {
        cout << "Error opening the file " << endl;
    }


    //humara board save karne k liye ye loop ha
    for (int i = 0; i < 9; i++) {
        for (int j = 1; j < 9; j++) {
            outFile << arr2D[i][j];
        }
        outFile << endl;
    }


    //this is to save kis ki bari ha

    if (white) {
        outFile << "White" << endl;
    } else {
        outFile << "Black" << endl;
    }

    // castle ki cheezay
    outFile << kingMovedWhite << endl;
    outFile << kingMovedBlack << endl;
    outFile << rookMovedWhiteleft << endl;
    outFile << rookMovedWhiteRight << endl;
    outFile << rookMovedBlackLeft << endl;
    outFile << rookMovedBlackRight << endl;


    outFile.close();

    cout << "GAME HAS BEEN SAVED " << endl;
}


void loadFile(bool &white) {
    ifstream inFile("SaveFile.txt");

    if (!inFile) {
        cout << "Error while opening the file... " << endl;
        return;
    }
    string filehistory;
    char tempBoard[9][9];
    for (int i = 0; i < 8; i++) {
        if (!getline(inFile, filehistory)) {
            cout << "Invalid file " << endl;
            return;
        }

        for (int j = 0; j < 9; j++) {
            char piece = filehistory[j];
            tempBoard[i][j] = piece;
        }
    }

    if (filehistory == "White ") {
        white = true;
    } else {
        white = false;
    }

    bool tempBlackKing, tempWhiteKing, tempRookWhiteLeft, tempRookWhiteRight, tempRookBlackLeft, tempRookBlackRight;

    inFile >> tempWhiteKing;
    inFile >> tempBlackKing;

    inFile >> tempRookWhiteRight;
    inFile >> tempRookWhiteLeft;
    inFile >> tempRookBlackRight;
    inFile >> tempRookBlackLeft;

    inFile.close();

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            arr2D[i][j + 1] = tempBoard[i][j];
        }
    }
    white = tempWhiteKing;
    kingMovedWhite = tempWhiteKing;
    kingMovedBlack = tempBlackKing;
    rookMovedWhiteleft = tempRookWhiteLeft;
    rookMovedBlackRight = tempRookBlackRight;
    rookMovedBlackLeft = tempRookBlackLeft;
    rookMovedWhiteRight = tempRookWhiteRight;


    cout <<"Game loaded!!" << endl;


}


int main() {
    int choice;
    cout << "=====WELCOME TO OUR CHESS:=====" << endl;
    cout << "1) New Game:"<<endl;
    cout << "2) Load Game:"<<endl;
    cout << "3) Help:"<<endl;
    cout << "4) Quit:"<<endl;
    cout << "================================"<<endl;
    cout<<"Enter Choice:"<<endl;
    if (!(cin>>choice)) {
        cout << "Invalid input! Enter a number.\n";

        cin.clear();
        cin.ignore();

    }
    switch (choice) {
        case 1:{
            cout <<"New Game" << endl;
            resetGame();
            move_input();
            break;
        }
        case 2: {
            cout<<"Load Game"<<endl;
            bool turnWhite = true;
            loadFile(turnWhite);
            printBoard();
            move_input();
            break;
        }
        case 3: {
            cout<<"Help"<<endl;
            help();
            break;
        }
        case 4: {
            cout<<"Quit"<<endl;
            return 0;
        }
        default: {
            cout<<"Invalid input Enter a number (1-4)."<<endl;
        }

    }
    return 0;
}
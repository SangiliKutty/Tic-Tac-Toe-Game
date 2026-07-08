#include <iostream>
using namespace std;

char board[3][3];
char currentPlayer = 'X';

// Board initialize
void initializeBoard()
{
    char value = '1';

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            board[i][j] = value++;
        }
    }
}

// Display Board
void displayBoard()
{
    cout << "\n";

    for(int i = 0; i < 3; i++)
    {
        cout << " " << board[i][0]
             << " | " << board[i][1]
             << " | " << board[i][2] << endl;

        if(i < 2)
            cout << "---|---|---" << endl;
    }

    cout << endl;
}

// Player Move
bool makeMove(int position)
{
    int row = (position - 1) / 3;
    int col = (position - 1) % 3;

    if(position >= 1 && position <= 9 &&
       board[row][col] != 'X' &&
       board[row][col] != 'O')
    {
        board[row][col] = currentPlayer;
        return true;
    }

    return false;
}

// Check Winner
bool checkWinner()
{
    // Rows
    for(int i = 0; i < 3; i++)
    {
        if(board[i][0] == board[i][1] &&
           board[i][1] == board[i][2])
            return true;
    }

    // Columns
    for(int i = 0; i < 3; i++)
    {
        if(board[0][i] == board[1][i] &&
           board[1][i] == board[2][i])
            return true;
    }

    // Diagonal
    if(board[0][0] == board[1][1] &&
       board[1][1] == board[2][2])
        return true;

    if(board[0][2] == board[1][1] &&
       board[1][1] == board[2][0])
        return true;

    return false;
}
// Check Draw
bool checkDraw()
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }

    return true;
}

// Main Function
int main()
{
    char playAgain;

    do
    {
        initializeBoard();
        currentPlayer = 'X';

        int position;

        while(true)
        {
            displayBoard();

            cout << "Player " << currentPlayer
                 << ", Enter Position (1-9): ";

            cin >> position;

            if(!makeMove(position))
            {
                cout << "\nInvalid Move! Try Again.\n";
                continue;
            }

            if(checkWinner())
            {
                displayBoard();
                cout << "\n🎉 Player "
                     << currentPlayer
                     << " Wins!\n";
                break;
            }

            if(checkDraw())
            {
                displayBoard();
                cout << "\nGame Draw!\n";
                break;
            }

            if(currentPlayer == 'X')
                currentPlayer = 'O';
            else
                currentPlayer = 'X';
        }

        cout << "\nDo You Want to Play Again? (Y/N): ";
        cin >> playAgain;

    } while(playAgain == 'Y' || playAgain == 'y');

    cout << "\nThank You for Playing Tic Tac Toe!\n";

    return 0;
}
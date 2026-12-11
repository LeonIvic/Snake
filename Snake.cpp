#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>

using namespace std;

// Game settings
const int width = 20;
const int height = 15;

// Snake position
int x, y;

// Food position
int foodX, foodY;

// Snake body
int tailX[100], tailY[100];
int tailLength = 0;

// Game variables
int score = 0;
bool gameOver = false;

// Movement
enum Direction { STOP, LEFT, RIGHT, UP, DOWN };
Direction dir = STOP;


// Start the game
void Setup()
{
    x = width / 2;
    y = height / 2;

    srand(time(0));

    foodX = rand() % width;
    foodY = rand() % height;
}


// Draw everything
void Draw()
{
HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

COORD position;
position.X = 0;
position.Y = 0;

SetConsoleCursorPosition(console, position);

    for (int i = 0; i < width + 2; i++)
        cout << "#";

    cout << endl;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (j == 0)
                cout << "#";

            if (i == y && j == x)
                cout << "O";

            else if (i == foodY && j == foodX)
                cout << "*";

            else
            {
                bool printTail = false;

                for (int k = 0; k < tailLength; k++)
                {
                    if (tailX[k] == j && tailY[k] == i)
                    {
                        cout << "o";
                        printTail = true;
                    }
                }

                if (!printTail)
                    cout << " ";
            }

            if (j == width - 1)
                cout << "#";
        }

        cout << endl;
    }

    for (int i = 0; i < width + 2; i++)
        cout << "#";

    cout << endl;

    cout << "Score: " << score << endl;
    cout << "WASD = Move | X = Exit" << endl;
}


// Keyboard input
void Input()
{
    if (_kbhit())
    {
        switch (_getch())
        {
            case 'a':
                dir = LEFT;
                break;

            case 'd':
                dir = RIGHT;
                break;

            case 'w':
                dir = UP;
                break;

            case 's':
                dir = DOWN;
                break;

            case 'x':
                gameOver = true;
                break;
        }
    }
}


// Game logic
void Logic()
{
    int previousX = tailX[0];
    int previousY = tailY[0];

    int previous2X, previous2Y;

    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < tailLength; i++)
    {
        previous2X = tailX[i];
        previous2Y = tailY[i];

        tailX[i] = previousX;
        tailY[i] = previousY;

        previousX = previous2X;
        previousY = previous2Y;
    }

    switch (dir)
    {
        case LEFT:
            x--;
            break;

        case RIGHT:
            x++;
            break;

        case UP:
            y--;
            break;

        case DOWN:
            y++;
            break;

        default:
            break;
    }

    // Wall collision
    if (x < 0 || x >= width ||
        y < 0 || y >= height)
    {
        gameOver = true;
    }

    // Tail collision
    for (int i = 0; i < tailLength; i++)
    {
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;
    }

    // Eating food
    if (x == foodX && y == foodY)
    {
        score += 10;
        tailLength++;

        foodX = rand() % width;
        foodY = rand() % height;
    }
}


// Main function
int main()
{
    Setup();

    // Hide the console cursor
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(console, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(console, &cursorInfo);

    // Game timer
    DWORD lastMove = GetTickCount();

    while (!gameOver)
    {
        Input();

        DWORD currentTime = GetTickCount();

        // Move every 100 milliseconds
        if (currentTime - lastMove >= 100)
        {
            Logic();
            Draw();

            lastMove = currentTime;
        }

        Sleep(1);
    }

    cout << "\nGAME OVER!" << endl;
    cout << "Final score: " << score << endl;

    return 0;
}

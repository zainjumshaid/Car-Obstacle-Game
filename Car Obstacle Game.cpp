#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>

using namespace std;

const int width = 20;
const int height = 20;

int carX;
int score;
int lives;

int obsX[3], obsY[3];
int bonusX, bonusY;
char bonusType;

bool gameOver;

// ================= FUNCTION DECLARATIONS =================
void setup();
void draw();
void input();
void logic();
void mainMenu();
void instructions();
void gameOverScreen();

// ================= GAME SETUP =================
void setup()
{
    gameOver = false;
    score = 0;
    lives = 3;
    carX = width / 2;

    for (int i = 0; i < 3; i++)
    {
        obsX[i] = rand() % width;
        obsY[i] = rand() % height;
    }

    bonusX = rand() % width;
    bonusY = rand() % height;
    bonusType = (rand() % 2 == 0) ? 'F' : '+';
}

// ================= DRAW GAME =================
void draw()
{
    system("cls");

    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            bool printed = false;

            if (y == height - 1 && x == carX)
            {
                cout << "C";
                printed = true;
            }

            for (int i = 0; i < 3; i++)
            {
                if (obsX[i] == x && obsY[i] == y)
                {
                    cout << "#";
                    printed = true;
                }
            }

            if (bonusX == x && bonusY == y)
            {
                cout << bonusType;
                printed = true;
            }

            if (!printed)
                cout << " ";
        }
        cout << endl;
    }

    for (int i = 0; i < width + 2; i++)
        cout << "#";

    cout << "\nScore: " << score << "   Lives: " << lives << endl;
}

// ================= INPUT =================
void input()
{
    if (_kbhit())
    {
        char ch = _getch();

        if (ch == 'a' || ch == 'A')
            carX--;

        if (ch == 'd' || ch == 'D')
            carX++;

        if (carX < 0) carX = 0;
        if (carX >= width) carX = width - 1;
    }
}

// ================= LOGIC =================
void logic()
{
    for (int i = 0; i < 3; i++)
    {
        obsY[i]++;

        if (obsY[i] >= height)
        {
            obsY[i] = 0;
            obsX[i] = rand() % width;
            score += 5;
        }

        if (obsY[i] == height - 1 && obsX[i] == carX)
        {
            lives--;
            obsY[i] = 0;
            obsX[i] = rand() % width;
        }
    }

    bonusY++;

    if (bonusY >= height)
    {
        bonusY = 0;
        bonusX = rand() % width;
        bonusType = (rand() % 2 == 0) ? 'F' : '+';
    }

    if (bonusY == height - 1 && bonusX == carX)
    {
        if (bonusType == 'F')
            score += 10;
        else
            lives++;

        bonusY = 0;
        bonusX = rand() % width;
    }

    if (lives <= 0)
        gameOver = true;
}

// ================= MAIN MENU =================
void mainMenu()
{
    system("cls");
    cout << "=============================\n";
    cout << "       CAR OBSTACLE GAME        \n";
    cout << "=============================\n\n";
    cout << "1. Start Game\n";
    cout << "2. Instructions\n";
    cout << "3. Exit\n\n";
    cout << "Select Option: ";
}

// ================= INSTRUCTIONS =================
void instructions()
{
    system("cls");
    cout << "========= INSTRUCTIONS =========\n\n";
    cout << "A / a  -> Move Left\n";
    cout << "D / d  -> Move Right\n\n";
    cout << "C  = Your Car\n";
    cout << "#  = Obstacle\n";
    cout << "F  = Bonus Score (+10)\n";
    cout << "+  = Extra Life\n\n";
    cout << "Avoid obstacles and survive!\n\n";
    cout << "Press any key to return...";
    _getch();
}

// ================= GAME OVER SCREEN =================
void gameOverScreen()
{
    system("cls");
    cout << "=====================\n";
    cout << "      GAME OVER      \n";
    cout << "=====================\n\n";
    cout << "Final Score: " << score << "\n\n";
    cout << "1. Play Again\n";
    cout << "2. Exit\n\n";
    cout << "Choose: ";
}

// ================= MAIN =================
int main()
{
    srand(time(0));
    int choice;

    while (true)
    {
        mainMenu();
        cin >> choice;

        if (choice == 1)
        {
            setup();
            while (!gameOver)
            {
                draw();
                input();
                logic();
                Sleep(100);
            }

            gameOverScreen();
            cin >> choice;

            if (choice == 2)
                break;
        }
        else if (choice == 2)
        {
            instructions();
        }
        else if (choice == 3)
        {
            break;
        }
    }

    return 0;
}


#include <iostream>
#include <cstdlib>
#include <conio.h>
#include <windows.h>
#include <fstream>
using namespace std;
const int width = 20;
const int height = 20;
enum eDirection {STOP = 0, LEFT, RIGHT, UP, DOWN};
eDirection dir;
bool gameOver;
int x, y;
int fruitX, fruitY;
int goldX, goldY;
bool goldActive = false;
int poisonX, poisonY;
bool poisonActive = false;
int score;
int baseSpeed = 100;
int highScore = 0;
int tailX[100], tailY[100];
int nTail;
void Gotoxy(int x, int y) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(hOut, pos);
}
// 换颜色工具
// colorID: 颜色代码
void Color(int colorID) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), colorID);
}
void HideCursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    GetConsoleCursorInfo(hOut, &cci);
    cci.bVisible = false; // 可见性设为假
    SetConsoleCursorInfo(hOut, &cci);
}
void LoadHighScore() {
    ifstream infile ("highscore.txt");
    if(infile.is_open()) {
        infile >> highScore;
        infile.close();
    } else {
        highScore = 0;
    }
}
void SaveHighScore() {
    ofstream outfile("highscore.txt");
    if(outfile.is_open()) {
        outfile << highScore;
        outfile.close();
    }
}
void SelectDifficulty() {
    system("cls");
    cout << "=========================" << endl;
    cout << "贪吃蛇大作战" << endl;
    cout << "=========================" << endl;
    cout << "请选择难度：" << endl;
    cout << "1. 简单" << endl;
    cout << "2. 普通" << endl;
    cout << "3. 困难" << endl;
    cout << "请输入数字(1-3): ";
    char choice;
    choice = _getch();
    switch(choice) {
        case '1': baseSpeed = 200; break;
        case '2': baseSpeed = 100; break;
        case '3': baseSpeed = 50; break;
        default: baseSpeed = 100; break;
    }
}
void Setup() {
    HideCursor();
    dir = STOP;
    gameOver = false;
    x = width/2;
    y = height/2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
    nTail = 0;
    goldActive = false;
    poisonActive = false;
}
void Draw() {
    Gotoxy(0, 0);
    for(int i = 0; i < width; i++) {
        cout << "# ";
    }
    cout << endl;
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            if(j == 0 || j == width-1) {
                cout << "# ";
            }
            else if(i == y && j == x) {
                Color(14);
                cout << "0 ";
                Color(7);
            }
            else if(i == fruitY && j == fruitX) {
                Color(4);
                cout << "F ";
                Color(7);
            }
            else if(goldActive && i == goldY && j == goldX) {
                Color(14);
                cout << "$ ";
                Color(7);
            }
            else if(poisonActive && i == poisonY && j == poisonX) {
                Color(2);
                cout << "X ";
                Color(7);
            }
            else {
                bool print = false;
                for(int k = 0;k < nTail; k++) {
                    if(tailX[k] == j && tailY[k] == i) {
                        Color(2);
                        cout << "o ";
                        Color(7);
                        print = true;
                    }
                }
                if(!print) {
                    cout << "  ";
                }
            }
        }
        cout << endl;
    }
    for(int i = 0; i < width; i++) {
        cout << "# ";
    }
    cout << "\nScore: " << score << endl;
    cout << "High Score: " << highScore << endl;
    cout << endl;
}
void Input() {
    if(_kbhit()) {
        switch (_getch()) {
            case 'a': dir = LEFT; break;
            case 'd': dir = RIGHT; break;
            case 'w': dir = UP; break;
            case 's': dir = DOWN; break;
            case 'p': system("pause"); break;
        }
    }
}
void Logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;
    for (int i = 1; i < nTail; i++)
    {
        prev2X= tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    
    switch (dir) {
        case LEFT: x--; break;
        case RIGHT: x++; break;
        case UP: y--; break;
        case DOWN: y++; break;
        defult: break;
    }
    if(x == fruitX && y == fruitY) {
        score += 10;
        if(score > highScore) {
            highScore = score;
            SaveHighScore();
        }
        fruitX = rand() % width;
        fruitY = rand() % height;
        nTail++;
    }
    if(!goldActive && rand() % 100 == 0) {
        goldX = rand() % width;
        goldY = rand() % height;
        goldActive = true;
    }
    if(!poisonActive && rand() % 100 == 0) {
        poisonX = rand() % width;
        poisonY = rand() % height;
        poisonActive = true;
    }
    if(goldActive && x == goldX && y == goldY) {
        score += 50;
        if (score > highScore) {
            highScore = score;
            SaveHighScore();
        }
        goldActive = false;
    }
    if(poisonActive && x == poisonX && y == poisonY) {
        gameOver = true;
    }
    if(x==0 || x == width-1) {
        gameOver = true;
    }
    if(y < 0 || y >= height) {
        gameOver = true;
    }
    for(int k = 0; k < nTail; k++) {
        if(tailX[k] == x && tailY[k] == y) {
            gameOver = true;
        }
    }
}
int main() {
    LoadHighScore();
    char replay;
    do {
        SelectDifficulty();
        Setup();
        while(!gameOver) {
            Draw();
            Input();
            Logic();
            int speed = baseSpeed - score;
            if(speed < 10) speed = 10;
            Sleep(speed);
        }
        cout << "\n=== Game Over ===" << endl;
        cout << "Your final score is:" << score << endl;
        cout << "Try it again?(y/n)";
        cin >> replay;
    } while(replay == 'y' || replay == 'Y');
    return 0;
}
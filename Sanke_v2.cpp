#include <iostream>
#include <fstream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>
#include <algorithm>//这里面有排序函数，排行榜要用
using namespace std;
const int width = 60;
const int height = 25;
int baseDelay = 100;
void Gotoxy(int x, int y)
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(hOut, pos);
}

void HideCursor()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    GetConsoleCursorInfo(hOut, &cci);
    cci.bVisible = false;
    SetConsoleCursorInfo(hOut, &cci);
}

void Color(int colorID)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), colorID);
}
struct Point
{
    int x, y;
};
class Item
{
public:
    int x, y;
    Item(int _x = 0, int _y = 0) : x(_x), y(_y) {}
    virtual void Draw() = 0;
    virtual int GetScore() = 0;
    virtual int GetType() = 0;
    virtual ~Item() {}
};
class Apple : public Item
{
public:
    Apple(int _x, int _y) : Item(_x, _y) {}
    void Draw() override
    {
        Color(4);
        Gotoxy(x, y);
        cout << "@";
        Color(7);
    }
    int GetScore() override
    {
        return 10;
    }
    int GetType() override
    {
        return 1;
    }
};
class GoldApple : public Item
{
public:
    GoldApple(int _x, int _y) : Item(_x, _y) {}
    void Draw() override
    {
        Color(14);
        Gotoxy(x, y);
        cout << "$";
        Color(7);
    }
    int GetScore() override
    {
        return 50;
    }
    int GetType() override
    {
        return 2;
    }
};
class Poison : public Item
{
public:
    Poison(int _x, int _y) : Item(_x, _y) {}
    void Draw() override
    {
        Color(5);
        Gotoxy(x, y);
        cout << "X";
        Color(7);
    }
    int GetScore() override
    {
        return -20;
    }
    int GetType() override
    {
        return 3;
    }
};

class Snake
{
private:
    Point Head;
    vector<Point> body;
    int dir;
    enum
    {
        STOP = 0,
        LEFT,
        RIGHT,
        UP,
        DOWN
    };

public:
    Snake()
    {
        Head.x = width / 2;
        Head.y = height / 2;
        dir = STOP;
    }
    void ChangeDir(char key)
    {
        switch (key)
        {
        case 'a':
            if (dir != RIGHT)
                dir = LEFT;
            break;
        case 'd':
            if (dir != LEFT)
                dir = RIGHT;
            break;
        case 'w':
            if (dir != DOWN)
                dir = UP;
            break;
        case 's':
            if (dir != UP)
                dir = DOWN;
            break;
        }
    }
    void Move(bool ateFruit)
    {
        if (dir == STOP)
            return;
        Point OldHead = Head;
        switch (dir)
        {
        case LEFT:
            Head.x--;
            break;
        case RIGHT:
            Head.x++;
            break;
        case UP:
            Head.y--;
            break;
        case DOWN:
            Head.y++;
            break;
        }
        if (!ateFruit)
        {
            if (body.size() > 0)
            {
                Gotoxy(body.back().x, body.back().y);
                cout << " ";
            }
            else
            {
                Gotoxy(OldHead.x, OldHead.y);
                cout << " ";
            }
        }
        if (body.size() > 0 || ateFruit)
        {
            body.insert(body.begin(), OldHead);
            if (!ateFruit)
            {
                body.pop_back();
            }
        }
    }
    void Draw()
    {
        Color(14);
        Gotoxy(Head.x, Head.y);
        cout << "0";
        Color(2);
        for (int i = 0; i < body.size(); i++)
        {
            Gotoxy(body[i].x, body[i].y);
            cout << "o";
        }
        Color(7);
    }
    Point GetHead()
    {
        return Head;
    }
    bool CheckCollision(int x, int y)
    {
        for (int i = 0; i < body.size(); i++)
        {
            if (body[i].x == x && body[i].y == y)
            {
                return true;
            }
        }
        return false;
    }
};
class Map
{
private:
    vector<Item *> items;

public:
    Map()
    {
        items.push_back(new Apple(width/2, height/2));
    }
    ~Map()
    {
        for (auto p : items)
            delete p;
        items.clear();
    }
    void GenerateFruit(Snake &s, int type)
    {
        int x, y;
        while (true)
        {

            x = rand() % (width - 2) + 1;
            y = rand() % (height - 2) + 1;
            bool onSnake = (s.GetHead().x == x && s.GetHead().y == y) || s.CheckCollision(x,y);
            bool onItem = false;
            for(auto p : items) {
                if(p->x == x && p->y == y) {
                    onItem = true;
                    break;
                }
            }
            if(!onSnake && !onItem) {
                break;
            }
        }
        if(type == 0) {
            items.push_back(new Apple(x, y));
        }
        else if(type == 1) {
            int chance = rand() % 100;
            if(chance < 5) {
                items.push_back(new GoldApple(x, y));
            }
            else if(chance < 10) {
                items.push_back(new Poison(x, y));
            }
        }
    }
    void Draw()
    {
        for (auto p : items)
        {
            p->Draw();
        }
        Color(7);
        for (int i = 0; i < width; i++)
        {
            Gotoxy(i, 0);
            cout << "#";
            Gotoxy(i, height - 1);
            cout << "#";
        }
        for (int i = 0; i < height; i++)
        {
            Gotoxy(0, i);
            cout << "#";
            Gotoxy(width - 1, i);
            cout << "#";
        }
    }
    int CheckFruit(Point head)
    {
        for(auto it = items.begin(); it != items.end(); ++it) {
            Item* p = *it;
            if(p->x == head.x && p->y == head.y) {
                int score = p->GetScore();
                delete p;
                items.erase(it);
                return score;
            }
        }
        return 0;
    }
    bool HasApple()
    {
        for(auto p : items) {
            if(p->GetType() == 1) {
                return true;
            }
        }
        return false;
    }
};
void SelectDifficulty()
{
    system("cls");
    cout << "\n\n";
    cout << "    =========================" << endl;
    cout << "       贪 吃 蛇  v 2 . 0     " << endl;
    cout << "    =========================" << endl;
    cout << "\n";
    cout << "      请选择难度:            " << endl;
    cout << "\n";
    cout << "      1. 萌新 (简单 - 慢)    " << endl;
    cout << "      2. 进阶 (普通 - 中)    " << endl;
    cout << "      3. 大神 (困难 - 快)    " << endl;
    cout << "\n";
    cout << "    =========================" << endl;
    cout << "    按数字键 1-3 选择...     " << endl;
    char key = _getch();
    switch (key)
    {
    case '1':
        baseDelay = 200;
        break;
    case '2':
        baseDelay = 100;
        break;
    case '3':
        baseDelay = 50;
        break;
    default:
        baseDelay = 100;
        break;
    }
    system("cls");
}
int LoadHighScore()
{
    ifstream inFile("save.txt");
    int bestScore = 0;
    if (inFile.is_open())
    {
        inFile >> bestScore;
        inFile.close();
    }
    return bestScore;
}
void SaveHighScore(int score)
{
    ofstream outFile("save.txt");
    if (outFile.is_open())
    {
        outFile << score;
        outFile.close();
    }
}
void ManageRanking(int newScore) {
    vector<int> scores;
    ifstream inFile("ranking.txt");
    if (inFile.is_open()) {
        int temp;
        while(inFile >> temp) {
            scores.push_back(temp);
        }
        inFile.close();
    }
    scores.push_back(newScore);
    sort(scores.begin(), scores.end(), greater<int>());
    if(scores.size() > 5) {
        scores.resize(5);
    }
    ofstream outFile("ranking.txt");
    if(outFile.is_open()) {
        for(auto s : scores) {
            outFile << s << endl;
        }
        outFile.close();
    }
    Gotoxy(width/4, height/2 - 5);
    cout << "=== HALL OF FAME ===";
    for(int i = 0; i < scores.size(); i++) {
        Gotoxy(width / 4, height / 2 - 3 + i);
        if(scores[i] == newScore) {
            Color(14);
            cout << "No." << i + 1 << ":" << scores[i] << " <-- New!";
            Color(7);
        } else {
            cout << "No." << i + 1 << ":" << scores[i];
        }
    }
}

int main()
{
    system("mode con: cols=100 lines=30");
    srand(time(0));
    HideCursor();
    while (true)
    {
        SelectDifficulty();
        Snake snake;
        Map map;
        bool gameOver = false;
        int score = 0;
        int bestScore = LoadHighScore();
        while (!gameOver)
        {
            Color(7);
            Gotoxy(0, height);
            cout << "Score: " << score << endl;
            if (_kbhit())
            {
                char key = _getch();
                snake.ChangeDir(tolower(key));
            }
            bool ateFruit = false;
            Point head = snake.GetHead();
            int scoreChange = map.CheckFruit(head);
            if (scoreChange != 0)
            {
                score += scoreChange;
                if (score < 0) {
                    score = 0;
                }
                ateFruit = true;
                map.GenerateFruit(snake, 1);
            }
            if(!map.HasApple()) {
                map.GenerateFruit(snake, 0);
            }
            snake.Move(ateFruit);
            Point newHead = snake.GetHead();
            if (newHead.x <= 0 || newHead.x >= width - 1 || newHead.y <= 0 || newHead.y >= height - 1)
            {
                gameOver = true;
            }
            if (snake.CheckCollision(newHead.x, newHead.y))
            {
                gameOver = true;
            }
            map.Draw();
            snake.Draw();
            Color(7);
            Gotoxy(0, height);
            cout << "Score: " << score << "  Best: " << bestScore;
            int currentSpeed = baseDelay - (score / 10) * 2;
            if (currentSpeed < 30)
                currentSpeed = 30;
            Sleep(currentSpeed);
            if (score > bestScore)
            {
                bestScore = score;
                SaveHighScore(bestScore);
            }
        }
        system("cls");
        Gotoxy(width / 2 - 4, height / 2 - 2);
        Color(4);
        cout << "GAME OVER!";
        Gotoxy(width / 2 - 4, height / 2);
        Color(7);
        cout << "Score: " << score;
        ManageRanking(score);
        Gotoxy(width / 2 - 8, height / 2 + 5);
        system("pause");
        Gotoxy(width / 2 - 8, height / 2 + 2);
        cout << "按 'R' 重来，按 'Q' 退出";
        char key;
        while (true)
        {
            key = _getch();
            if (key == 'r' || key == 'R')
            {
                break;
            }
            if (key == 'q' || key == 'Q')
            {
                return 0;
            }
        }
    }
    return 0;
}
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime> // To make spawn value more random
#include <queue>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Node {
    int x, y;
    int g, h, f;
    Node* parent;
    
    Node(int x, int y, int g = 0, int h = 0, Node* parent = nullptr) 
        : x(x), y(y), g(g), h(h), f(g + h), parent(parent) {}
};

bool operator<(const Node& a, const Node& b) {
    return a.f > b.f; // Min-heap based on f value
}

bool gameOver;
const int width = 20;
const int height = 20;
int x, y, fruitX, fruitY, score;
int tailX[100], tailY[100];
int nTail;
enum eDirecton { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirecton dir;
vector<pair<int, int>> path;

void Setup() {
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    srand(time(0)); // Seed the random number generator
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
    path.clear();
}

void Draw() {
    system("cls"); // Clear the console
    cout << endl << " ";
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0)
                cout << " #";
            if (i == y && j == x)
                cout << "O";
            else if (i == fruitY && j == fruitX)
                cout << "F";
            else {
                bool print = false;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        cout << "o";
                        print = true;
                    }
                }
                if (!print)
                    cout << " ";
            }

            if (j == width - 1)
                cout << "#";
        }
        cout << endl;
    }

    cout << " ";
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;
    cout << " Score:" << score << endl;
}

void Input() {
    if (_kbhit()) {
        switch (_getch()) {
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
        default:
            break;
        }
    }
}

bool isSafe(int x, int y) {
    if (x >= width || x < 0 || y >= height || y < 0) return false;
    for (int i = 0; i < nTail; i++)
        if (tailX[i] == x && tailY[i] == y)
            return false;
    return true;
}

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2); // Manhattan distance
}

vector<pair<int, int>> AStarSearch(int startX, int startY, int goalX, int goalY) {
    priority_queue<Node> openSet;
    vector<vector<bool>> closedSet(width, vector<bool>(height, false));
    vector<pair<int, int>> path;

    Node start(startX, startY, 0, heuristic(startX, startY, goalX, goalY));
    openSet.push(start);

    while (!openSet.empty()) {
        Node current = openSet.top();
        openSet.pop();

        if (current.x == goalX && current.y == goalY) {
            Node* temp = &current;
            while (temp != nullptr) {
                path.push_back({ temp->x, temp->y });
                temp = temp->parent;
            }
            reverse(path.begin(), path.end());
            return path;
        }

        closedSet[current.x][current.y] = true;

        vector<pair<int, int>> directions = { {0,1}, {1,0}, {0,-1}, {-1,0} };
        for (auto d : directions) {
            int newX = current.x + d.first;
            int newY = current.y + d.second;
            if (isSafe(newX, newY) && !closedSet[newX][newY]) {
                int newG = current.g + 1;
                int newH = heuristic(newX, newY, goalX, goalY);
                int newF = newG + newH;
                openSet.push(Node(newX, newY, newG, newH, new Node(current)));
            }
        }
    }
    return path;
}

void FollowPath() {
    if (!path.empty()) {
        int nextX = path[1].first;
        int nextY = path[1].second;
        path.erase(path.begin());
        if (nextX > x) dir = RIGHT;
        else if (nextX < x) dir = LEFT;
        else if (nextY > y) dir = DOWN;
        else if (nextY < y) dir = UP;
    }
}

void Logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;
    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    if (path.empty() || (x == path.back().first && y == path.back().second)) {
        path = AStarSearch(x, y, fruitX, fruitY);
    }
    FollowPath();

    switch (dir) {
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

    if (x >= width) x = 0; else if (x < 0) x = width - 1;
    if (y >= height) y = 0; else if (y < 0) y = height - 1;

    for (int i = 0; i < nTail; i++)
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;

    if (x == fruitX && y == fruitY) {
        score += 10;
        fruitX = rand() % width;
        fruitY = rand() % height;
        nTail++;
    }
}

int main() {
    // Will make cout much faster
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    system("MODE con cols=24 lines=25");
    Setup();
    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(50); // Adjust the speed of the game
    }
    return 0;
}

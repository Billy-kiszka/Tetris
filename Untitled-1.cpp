#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <conio.h>   // _kbhit, _getch (Windows)
#include <ctime>
#include <cstdlib>

using namespace std;

const int WIDTH = 10;
const int HEIGHT = 20;

struct Point {
    int x, y;
};

struct Tetromino {
    vector<vector<Point>> rotations; // 4 rotacje
    int rotationIndex;
    Point pos;
};

vector<string> board(HEIGHT, string(WIDTH, ' '));
vector<Tetromino> tetrominos;

void initTetrominos() {
    tetrominos.clear();

    // I
    tetrominos.push_back({
        {
            { {0,1}, {1,1}, {2,1}, {3,1} },
            { {2,0}, {2,1}, {2,2}, {2,3} },
            { {0,2}, {1,2}, {2,2}, {3,2} },
            { {1,0}, {1,1}, {1,2}, {1,3} }
        },
        0,
        {3, 0}
    });

    // O
    tetrominos.push_back({
        {
            { {1,0}, {2,0}, {1,1}, {2,1} },
            { {1,0}, {2,0}, {1,1}, {2,1} },
            { {1,0}, {2,0}, {1,1}, {2,1} },
            { {1,0}, {2,0}, {1,1}, {2,1} }
        },
        0,
        {3, 0}
    });

    // T
    tetrominos.push_back({
        {
            { {1,0}, {0,1}, {1,1}, {2,1} },
            { {1,0}, {1,1}, {2,1}, {1,2} },
            { {0,1}, {1,1}, {2,1}, {1,2} },
            { {1,0}, {0,1}, {1,1}, {1,2} }
        },
        0,
        {3, 0}
    });

    // L
    tetrominos.push_back({
        {
            { {0,0}, {0,1}, {1,1}, {2,1} },
            { {1,0}, {2,0}, {1,1}, {1,2} },
            { {0,1}, {1,1}, {2,1}, {2,2} },
            { {1,0}, {1,1}, {0,2}, {1,2} }
        },
        0,
        {3, 0}
    });

    // J
    tetrominos.push_back({
        {
            { {2,0}, {0,1}, {1,1}, {2,1} },
            { {1,0}, {1,1}, {1,2}, {2,2} },
            { {0,1}, {1,1}, {2,1}, {0,2} },
            { {0,0}, {1,0}, {1,1}, {1,2} }
        },
        0,
        {3, 0}
    });

    // S
    tetrominos.push_back({
        {
            { {1,0}, {2,0}, {0,1}, {1,1} },
            { {1,0}, {1,1}, {2,1}, {2,2} },
            { {1,1}, {2,1}, {0,2}, {1,2} },
            { {0,0}, {0,1}, {1,1}, {1,2} }
        },
        0,
        {3, 0}
    });

    // Z
    tetrominos.push_back({
        {
            { {0,0}, {1,0}, {1,1}, {2,1} },
            { {2,0}, {1,1}, {2,1}, {1,2} },
            { {0,1}, {1,1}, {1,2}, {2,2} },
            { {1,0}, {0,1}, {1,1}, {0,2} }
        },
        0,
        {3, 0}
    });
}

bool isInside(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

bool canPlace(const Tetromino &t) {
    for (auto &p : t.rotations[t.rotationIndex]) {
        int nx = t.pos.x + p.x;
        int ny = t.pos.y + p.y;
        if (!isInside(nx, ny) || board[ny][nx] != ' ')
            return false;
    }
    return true;
}

void placeTetromino(const Tetromino &t, char c) {
    for (auto &p : t.rotations[t.rotationIndex]) {
        int nx = t.pos.x + p.x;
        int ny = t.pos.y + p.y;
        if (isInside(nx, ny))
            board[ny][nx] = c;
    }
}

void clearLines(int &score, int &linesCleared) {
    for (int y = HEIGHT - 1; y >= 0; --y) {
        bool full = true;
        for (int x = 0; x < WIDTH; ++x) {
            if (board[y][x] == ' ') {
                full = false;
                break;
            }
        }
        if (full) {
            for (int yy = y; yy > 0; --yy) {
                board[yy] = board[yy - 1];
            }
            board[0] = string(WIDTH, ' ');
            score += 100;
            linesCleared++;
            y++; // sprawdź ponownie tę samą linię po przesunięciu
        }
    }
}

void draw(int score, int level, int linesCleared) {
    system("cls");
    cout << "TETRIS\n";
    cout << "Score: " << score << "  Level: " << level << "  Lines: " << linesCleared << "\n";
    cout << "Controls: A - left, D - right, S - down, W - rotate, Space - hard drop, Q - quit\n\n";

    for (int y = 0; y < HEIGHT; ++y) {
        cout << "|";
        for (int x = 0; x < WIDTH; ++x) {
            cout << (board[y][x] == ' ' ? ' ' : board[y][x]);
        }
        cout << "|\n";
    }
    for (int i = 0; i < WIDTH + 2; ++i) cout << "-";
    cout << "\n";
}

int main() {
    initTetrominos();
    int score = 0;
    int linesCleared = 0;
    int level = 1;
    bool gameOver = false;

    srand((unsigned)time(nullptr));

    Tetromino current = tetrominos[rand() % tetrominos.size()];
    current.pos = {3, 0};
    current.rotationIndex = 0;

    if (!canPlace(current)) {
        cout << "Cannot place first piece. Exiting.\n";
        return 0;
    }

    int tick = 0;
    int tickSpeed = 20; // im mniejsza wartość, tym szybciej spada

    while (!gameOver) {
        // Input
        if (_kbhit()) {
            int key = _getch();
            Tetromino temp = current;

            if (key == 'a' || key == 'A') { // left
                temp.pos.x--;
                if (canPlace(temp)) current = temp;
            } else if (key == 'd' || key == 'D') { // right
                temp.pos.x++;
                if (canPlace(temp)) current = temp;
            } else if (key == 's' || key == 'S') { // down
                temp.pos.y++;
                if (canPlace(temp)) current = temp;
            } else if (key == 'w' || key == 'W') { // rotate
                temp.rotationIndex = (temp.rotationIndex + 1) % 4;
                if (canPlace(temp)) current = temp;
            } else if (key == ' ') { // hard drop
                while (true) {
                    Tetromino fall = current;
                    fall.pos.y++;
                    if (canPlace(fall)) {
                        current = fall;
                    } else {
                        break;
                    }
                }
            } else if (key == 'q' || key == 'Q') {
                gameOver = true;
            }
        }

        // Gravity
        if (tick % tickSpeed == 0) {
            Tetromino temp = current;
            temp.pos.y++;
            if (canPlace(temp)) {
                current = temp;
            } else {
                // Zapisz na planszy
                placeTetromino(current, '#');
                clearLines(score, linesCleared);

                // Level up co 10 linii
                level = linesCleared / 10 + 1;
                tickSpeed = max(5, 20 - (level - 1) * 2);

                // Nowy klocek
                current = tetrominos[rand() % tetrominos.size()];
                current.pos = {3, 0};
                current.rotationIndex = 0;
                if (!canPlace(current)) {
                    gameOver = true;
                }
            }
        }

        // Rysowanie (tymczasowe wstawienie aktualnego klocka)
        vector<string> backup = board;
        placeTetromino(current, '#');
        draw(score, level, linesCleared);
        board = backup;

        this_thread::sleep_for(chrono::milliseconds(30));
        tick++;
    }

    system("cls");
    cout << "GAME OVER\n";
    cout << "Final score: " << score << "\n";
    cout << "Lines cleared: " << linesCleared << "\n";
    cout << "Level reached: " << level << "\n";
    return 0;
}

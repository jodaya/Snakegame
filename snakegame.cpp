#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>

using namespace std;

// Enum for direction
enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };

// Constants
const int WIDTH = 20;
const int HEIGHT = 10;
const string HIGH_SCORE_FILE = "highscore.txt";

class Snake {
private:
    vector<pair<int, int>> body;
    Direction dir;
    bool grow;

public:
    Snake() {
        // Initialize snake in the middle of the screen
        body.push_back({WIDTH/2, HEIGHT/2});
        dir = RIGHT; // Start moving to the right
        grow = false;
    }

    void ChangeDirection(Direction newDir) {
        if ((dir == LEFT && newDir != RIGHT) ||
            (dir == RIGHT && newDir != LEFT) ||
            (dir == UP && newDir != DOWN) ||
            (dir == DOWN && newDir != UP) ||
            (dir == STOP)) {
            dir = newDir;
        }
    }

    void Move() {
        pair<int, int> newHead = body[0];
        switch (dir) {
            case LEFT:  newHead.first--; break;
            case RIGHT: newHead.first++; break;
            case UP:    newHead.second--; break;
            case DOWN:  newHead.second++; break;
        }
        body.insert(body.begin(), newHead);
        if (!grow) {
            body.pop_back();
        } else {
            grow = false;
        }
    }

    void Grow() {
        grow = true;
    }

    bool CheckCollision() const {
        if (body[0].first <= 0 || body[0].first >= WIDTH-1 ||
            body[0].second <= 0 || body[0].second >= HEIGHT-1) {
            return true;
        }
        for (size_t i = 1; i < body.size(); i++) {
            if (body[0] == body[i]) {
                return true;
            }
        }
        return false;
    }

    const vector<pair<int, int>>& GetBody() const {
        return body;
    }

    Direction GetDirection() const {
        return dir;
    }
};

class Food {
private:
    pair<int, int> position;
    Snake& snake;

public:
    Food(Snake& s) : snake(s) {
        Respawn();
    }

    void Respawn() {
        bool validPosition;
        do {
            validPosition = true;
            position.first = rand() % (WIDTH - 2) + 1;
            position.second = rand() % (HEIGHT - 2) + 1;

            for (const auto& segment : snake.GetBody()) {
                if (position == segment) {
                    validPosition = false;
                    break;
                }
            }
        } while (!validPosition);
    }

    pair<int, int> GetPosition() const {
        return position;
    }
};

class Game {
private:
    Snake snake;
    Food food;
    bool gameOver;
    int score;
    int highScore;
    int speed;
    int appleCount;//لحساب عدد التفاحات العادية الماكولة
bool isBigApple; // للتاكد من ان التفاحة كبيرة

    void LoadHighScore() {
        ifstream file(HIGH_SCORE_FILE);
        if (file.is_open()) {
            file >> highScore;
            file.close();
        } else {
            highScore = 0;
        }
    }

    void SaveHighScore() {
        ofstream file(HIGH_SCORE_FILE);
        if (file.is_open()) {
            file << highScore;
            file.close();
        }
    }

    void Draw() {
        system("cls");

        // Top border
        for (int i = 0; i < WIDTH; i++) cout << "#";
        cout << endl;

        for (int y = 1; y < HEIGHT - 1; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (x == 0 || x == WIDTH - 1) {
                    cout << "#";
                }
                else if (x == snake.GetBody()[0].first && y == snake.GetBody()[0].second) {
                    cout << "O"; // Head
                }
                else {
                    bool isBody = false;
                    for (size_t i = 1; i < snake.GetBody().size(); i++) {
                        if (x == snake.GetBody()[i].first && y == snake.GetBody()[i].second) {
                            cout << "o";
                            isBody = true;
                            break;
                        }
                    }
                    if (!isBody) {
                        if (x == food.GetPosition().first && y == food.GetPosition().second) {
    if (isBigApple) {
        cout << "\xF0\x9F\x8D\x8F"; // 🍏 تفاحة خضراء = الكبيرة
    } else {
        cout << "\xF0\x9F\x8D\x8E"; // 🍎 تفاحة عادية
    }
} else {
                            cout << " ";
                        }
                    }
                }
            }
            cout << endl;
        }

        // Bottom border
        for (int i = 0; i < WIDTH; i++) cout << "#";
        cout << endl;

        cout << "Score: " << score << "  High Score: " << highScore << endl;
        cout << "Controls: W (Up), A (Left), S (Down), D (Right), P (Pause)" << endl;
    }

    void Input() {
        if (_kbhit()) {
            switch (_getch()) {
                case 'a': snake.ChangeDirection(LEFT); break;
                case 'd': snake.ChangeDirection(RIGHT); break;
                case 'w': snake.ChangeDirection(UP); break;
                case 's': snake.ChangeDirection(DOWN); break;
                case 'p': Pause(); break;
                case 'x': gameOver = true; break;
            }
        }
    }
void ShowWelcomeScreen() {
    system("cls");
    cout << "=============================\n";
    cout <<  "WELLCOME TO THE SNAKE GAME\n";
    cout << "-----------------------------\n";
    cout << "use\n";
    cout << "W = Up\n";
    cout << "  S = Down\n";
    cout << "  D = Raght\n";
    cout << "  A = Left\n";
    cout << "-----------------------------\n";
    cout << "press any key to start\n";
    cout << "=============================\n";
    _getch(); // انتظر ضغط مفتاح
}
    void Pause() {
        cout << "Paused. Press 'P' again to resume..." << endl;
        while (true) {
            if (_kbhit() && _getch() == 'p') break;
            Sleep(100);
        }
    }

    void Logic() {
        snake.Move();

        if (snake.GetBody()[0] == food.GetPosition()) {
    snake.Grow();
    food.Respawn();

    if (isBigApple) {
        score += 10;  // تفاحة كبيرة
        isBigApple = false;
    } else {
        score += 5;   // تفاحة عادية
        appleCount++;
    }

    // كل 4 تفاحات عادية → المرة الجاية تفاحة كبيرة
    if (appleCount == 4) {
        isBigApple = true;
        appleCount = 0;
    }

    // زيادة السرعة كل 50 نقطة
    if (score % 50 == 0 && speed > 50) speed -= 10;

    // حفظ أعلى نتيجة
    if (score > highScore) {
        highScore = score;
        SaveHighScore();
    }
}

        if (snake.CheckCollision()) {
            gameOver = true;
        }
    }

public:
    Game() : snake(), food(snake), gameOver(false), score(0), speed(300), appleCount(0), isBigApple(false) {
        LoadHighScore();
    }

    void Run() {
      ShowWelcomeScreen();  
        while (!gameOver) {
            Draw();
            Input();
            Logic();
            Sleep(speed);
        }

        Draw(); // Show final frame
        cout << "\nGame Over! Final Score: " << score << endl;
        if (score == highScore) {
            cout << "New High Score!" << endl;
        }

        cout << "Press 'R' to Restart or 'X' to Exit." << endl;
        while (true) {
            if (_kbhit()) {
                char choice = _getch();
                if (choice == 'r' || choice == 'R') {
                    Game newGame;
                    newGame.Run();
                    break;
                } else if (choice == 'x' || choice == 'X') {
                    break;
                }
            }
        }
    }
};

int main() {
    srand(time(0)); // Seed random generator
    Game game;
    game.Run();
    return 0;
}

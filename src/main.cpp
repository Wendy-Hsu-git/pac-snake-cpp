#include <iostream>
#include <conio.h>
#include <ctime>   
#include <cstdlib> 
#include <windows.h> 
#include <string> 
#include <vector> 

#include "Snake.h"
#include "Map.h"
#include "Ghost.h"
#include "ConsoleHelper.h"

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_Q 113
#define KEY_Q_CAP 81
#define KEY_R 114
#define KEY_R_CAP 82
#define KEY_E 101
#define KEY_E_CAP 69

using namespace std;

void drawGameOverBox(string reason) {
    int boxX = 2;
    int boxY = 10;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 12);

    ConsoleHelper::gotoXY(boxX, boxY);     cout << "==============================";
    ConsoleHelper::gotoXY(boxX, boxY + 1); cout << "|          GAME OVER         |";
    ConsoleHelper::gotoXY(boxX, boxY + 2); cout << "==============================";

    ConsoleHelper::gotoXY(boxX, boxY + 4);
    SetConsoleTextAttribute(hConsole, 14);
    cout << "Reason: " << reason;

    ConsoleHelper::gotoXY(boxX, boxY + 6);
    SetConsoleTextAttribute(hConsole, 7);
    cout << "Press 'R' to Restart, 'E' to Exit";
}

void drawWinBox(int score) {
    int boxX = 2;
    int boxY = 10;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 10);

    ConsoleHelper::gotoXY(boxX, boxY);     cout << "==============================";
    ConsoleHelper::gotoXY(boxX, boxY + 1); cout << "|       CONGRATULATIONS!     |";
    ConsoleHelper::gotoXY(boxX, boxY + 2); cout << "==============================";

    ConsoleHelper::gotoXY(boxX, boxY + 4);
    SetConsoleTextAttribute(hConsole, 14);
    cout << "Final Score: " << score;

    ConsoleHelper::gotoXY(boxX, boxY + 6);
    SetConsoleTextAttribute(hConsole, 7);
    cout << "Press 'R' to Restart, 'E' to Exit";
}

int main() {
    srand((unsigned)time(0));
    ConsoleHelper::setupConsole();

    bool appRunning = true;

    while (appRunning) {
        Snake snake(14, 23);
        Map gameMap;

        // 3 Ghosts
        vector<Ghost> ghosts;
        ghosts.push_back(Ghost(13, 11, RED));
        ghosts.push_back(Ghost(14, 11, PINK));
        ghosts.push_back(Ghost(15, 11, CYAN));

        bool gameRunning = true;
        bool isWin = false;
        string gameOverReason = "";

        int foodEatenCount = 0;

        int score = 0;
        int ghostComboScore = 200;

        int currentDx = 0, currentDy = 0;
        int reqDx = 0, reqDy = 0;

        system("cls");
        gameMap.updateGame();
        gameMap.draw(snake, ghosts, score);

        while (gameRunning) {
            // --- 1. Input Buffering ---
            if (_kbhit()) {
                int input = _getch();
                if (input == 224 || input == 0) {
                    input = _getch();
                    switch (input) {
                    case KEY_UP:    reqDx = 0; reqDy = -1; break;
                    case KEY_DOWN:  reqDx = 0; reqDy = 1;  break;
                    case KEY_LEFT:  reqDx = -1; reqDy = 0; break;
                    case KEY_RIGHT: reqDx = 1;  reqDy = 0; break;
                    }
                }
                else if (input == KEY_Q || input == KEY_Q_CAP) {
                    gameRunning = false;
                    appRunning = false;
                }
            }

            if (currentDx == 0 && currentDy == 0) {
                currentDx = reqDx;
                currentDy = reqDy;
                if (currentDx == 0 && currentDy == 0) continue;
            }

            // --- 2. Movement & Collision ---
            int tryReqX = snake.body[0].x + reqDx;
            int tryReqY = snake.body[0].y + reqDy;
            if (tryReqX < 0) tryReqX = gameMap.getWidth() - 1;
            else if (tryReqX >= gameMap.getWidth()) tryReqX = 0;

            bool canTurn = !gameMap.isWall(tryReqX, tryReqY);
            if ((reqDx + currentDx == 0) && (reqDy + currentDy == 0)) canTurn = false;

            int finalDx = currentDx;
            int finalDy = currentDy;

            if (canTurn && (reqDx != 0 || reqDy != 0)) {
                finalDx = reqDx;
                finalDy = reqDy;
                currentDx = reqDx;
                currentDy = reqDy;
            }

            int nextX = snake.body[0].x + finalDx;
            int nextY = snake.body[0].y + finalDy;

            if (nextX < 0) nextX = gameMap.getWidth() - 1;
            else if (nextX >= gameMap.getWidth()) nextX = 0;

            if (gameMap.isWall(nextX, nextY)) {
                // Stop at wall
            }
            else {
                // Move snake
                if (!snake.moveTo(nextX, nextY)) {
                    gameOverReason = "You hit yourself";
                    gameRunning = false;
                }

                // Eat regular pellet
                if (gameRunning && gameMap.tryEatFood(nextX, nextY)) {
                    score += 10;
                    foodEatenCount++;
                    if (foodEatenCount % 5 == 0) {
                        snake.grow();
                    }
                }
                // Eat power pellet
                if (gameRunning && gameMap.tryEatPowerPellet(nextX, nextY)) {
                    score += 50;
                    snake.enablePowerUp(200); // Extend timer to 200 (~24s, designed for playing experience)
                    ghostComboScore = 200;
                }
            }

            // Check win condition
            if (gameMap.isClear()) {
                gameRunning = false;
                isWin = true;
            }

            snake.updatePowerUp();
            if (!snake.isPoweredUp) {
                ghostComboScore = 200;
            }

            if (gameRunning) {
                for (auto& ghost : ghosts) {
                    // --- A. Snake Head vs. Ghost ---
                    if (snake.body[0].x == ghost.pos.x && snake.body[0].y == ghost.pos.y) {
                        if (snake.isPoweredUp) {
                            ghost.respawn(gameMap);
                            score += ghostComboScore;
                            ghostComboScore *= 2;
                        }
                        else {
                            gameOverReason = "Walked into Ghost";
                            gameRunning = false;
                            break;
                        }
                    }

                    // --- B. Move Ghosts ---
                    ghost.move(gameMap, snake);

                    // --- C. Ghost vs. Snake Head ---
                    if (snake.body[0].x == ghost.pos.x && snake.body[0].y == ghost.pos.y) {
                        if (snake.isPoweredUp) {
                            ghost.respawn(gameMap);
                            score += ghostComboScore;
                            ghostComboScore *= 2;
                        }
                        else {
                            gameOverReason = "Ghost caught you";
                            gameRunning = false;
                            break;
                        }
                    }

                    // --- Updated: D. Ghost vs. Snake Body ---
                    // Shrink and deduct points only when not powered up
                    if (!snake.isPoweredUp) {
                        // Start at index 1 (head at index 0 was checked above)
                        bool hitBody = false;
                        for (size_t i = 1; i < snake.body.size(); i++) {
                            if (snake.body[i].x == ghost.pos.x && snake.body[i].y == ghost.pos.y) {
                                hitBody = true;
                                break;
                            }
                        }

                        if (hitBody) {
                            snake.shrink(); // Shrink body
                            score -= 100;   // Deduct score
                            if (score < 0) score = 0;
                            // Respawn ghost to prevent repeated hits on consecutive frames (designed for game)
                            ghost.respawn(gameMap);
                        }
                    }
                }
            }

            gameMap.updateGame();
            gameMap.draw(snake, ghosts, score);

            Sleep(180);
        }

        if (isWin) {
            drawWinBox(score);
        }
        else {
            drawGameOverBox(gameOverReason);
        }

        while (true) {
            int choice = _getch();
            if (choice == KEY_R || choice == KEY_R_CAP) break;
            if (choice == KEY_E || choice == KEY_E_CAP) { appRunning = false; break; }
        }
    }
    return 0;
}
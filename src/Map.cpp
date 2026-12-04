#include <iostream>
#include <cstdlib> 
#include <string>
#include <vector>
#include <windows.h> 

#include "Map.h"
#include "Ghost.h" 
#include "ConsoleHelper.h"

using namespace std;

Map::Map() {
    string mapDesign[] = {
        "############################",
        "#............##............#",
        "#.####.#####.##.#####.####.#",
        "#O####.#####.##.#####.####O#",
        "#.####.#####.##.#####.####.#",
        "#..........................#",
        "#.####.##.########.##.####.#",
        "#.####.##.########.##.####.#",
        "#......##....##....##......#",
        "######.##### ## #####.######",
        "     #.##### ## #####.#     ",
        "     #.##          ##.#     ",
        "     #.## ###==### ##.#     ",
        "######.## #      # ##.######",
        "      .   #      #   .      ",
        "######.## #      # ##.######",
        "     #.## ######## ##.#     ",
        "     #.##          ##.#     ",
        "     #.## ######## ##.#     ",
        "######.## ######## ##.######",
        "#............##............#",
        "#.####.#####.##.#####.####.#",
        "#.####.#####.##.#####.####.#",
        "#O..##.......  .......##..O#",
        "###.##.##.########.##.##.###",
        "###.##.##.########.##.##.###",
        "#......##....##....##......#",
        "#.##########.##.##########.#",
        "#.##########.##.##########.#",
        "#..........................#",
        "############################"
    };

    int totalLines = sizeof(mapDesign) / sizeof(mapDesign[0]);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y < totalLines && x < mapDesign[y].length()) {
                char cell = mapDesign[y][x];
                if (cell == '.') {
                    grid[y][x] = ' ';
                    foods.push_back({ x, y });
                }
                else if (cell == 'O') {
                    grid[y][x] = ' ';
                    powerPellets.push_back({ x, y });
                }
                else if (cell == ' ') {
                    grid[y][x] = ' ';
                }
                else {
                    grid[y][x] = cell;
                }
            }
            else {
                grid[y][x] = ' ';
            }
        }
    }
}

bool Map::isWall(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return true;
    return grid[y][x] == '#' || grid[y][x] == '=';
    //return grid[y][x] == '#';
}

bool Map::tryEatFood(int x, int y) {
    for (size_t i = 0; i < foods.size(); i++) {
        if (foods[i].x == x && foods[i].y == y) {
            foods.erase(foods.begin() + i);
            return true;
        }
    }
    return false;
}

bool Map::tryEatPowerPellet(int x, int y) {
    for (size_t i = 0; i < powerPellets.size(); i++) {
        if (powerPellets[i].x == x && powerPellets[i].y == y) {
            powerPellets.erase(powerPellets.begin() + i);
            return true;
        }
    }
    return false;
}

bool Map::isClear() {
    return foods.empty() && powerPellets.empty();
}

void Map::updateGame() { }

void writeToBuffer(CHAR_INFO* buffer, int width, int x, int y, string text, int color) {
    for (int i = 0; i < text.length(); i++) {
        if (x + i >= width) break;
        int index = y * width + (x + i);
        buffer[index].Char.AsciiChar = text[i];
        buffer[index].Attributes = color;
    }
}

void Map::draw(const Snake& snake, const vector<Ghost>& ghosts, int score) {
    int displayHeight = HEIGHT + 2;
    CHAR_INFO* buffer = new CHAR_INFO[displayHeight * WIDTH];

    for (int i = 0; i < displayHeight * WIDTH; i++) {
        buffer[i].Char.AsciiChar = ' ';
        buffer[i].Attributes = 0;
    }

    // 1. Map
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = y * WIDTH + x;
            char cell = grid[y][x];
            int color = 1;
            if (cell == '=') color = 7;
            buffer[index].Char.AsciiChar = cell;
            buffer[index].Attributes = (cell == ' ') ? 0 : color;
        }
    }

    // 2. Food
    for (const auto& f : foods) {
        int index = f.y * WIDTH + f.x;
        buffer[index].Char.AsciiChar = '.';
        buffer[index].Attributes = 14;
    }
    for (const auto& p : powerPellets) {
        int index = p.y * WIDTH + p.x;
        buffer[index].Char.AsciiChar = 'O';
        buffer[index].Attributes = 13;
    }

    // 3. Draw ghosts
    for (const auto& ghost : ghosts) {
        int ghostIdx = ghost.pos.y * WIDTH + ghost.pos.x;
        if (ghostIdx >= 0 && ghostIdx < WIDTH * HEIGHT) {
            buffer[ghostIdx].Char.AsciiChar = 'M';
            if (snake.isPoweredUp) {
                buffer[ghostIdx].Attributes = 9; // Blue
            }
            else {
                buffer[ghostIdx].Attributes = ghost.colorCode;
            }
        }
    }

    // 4. Snake
    for (size_t i = 1; i < snake.body.size(); i++) {
        int sx = snake.body[i].x;
        int sy = snake.body[i].y;
        if (sx >= 0 && sx < WIDTH && sy >= 0 && sy < HEIGHT) {
            int index = sy * WIDTH + sx;
            buffer[index].Char.AsciiChar = 'o';
            buffer[index].Attributes = snake.isPoweredUp ? 11 : 2;
        }
    }
    if (!snake.body.empty()) {
        int hx = snake.body[0].x;
        int hy = snake.body[0].y;
        if (hx >= 0 && hx < WIDTH && hy >= 0 && hy < HEIGHT) {
            int index = hy * WIDTH + hx;
            buffer[index].Char.AsciiChar = 'O';
            buffer[index].Attributes = snake.isPoweredUp ? 11 : 10;
        }
    }

    // 5. UI
    string scoreStr = "Score: " + to_string(score);
    writeToBuffer(buffer, WIDTH, 1, HEIGHT, scoreStr, 15);

    string lenStr = "Len: " + to_string(snake.body.size());
    writeToBuffer(buffer, WIDTH, 15, HEIGHT, lenStr, 7);

    if (snake.isPoweredUp) {
        string powerStr = "POWER MODE: " + to_string(snake.powerTimer);
        writeToBuffer(buffer, WIDTH, 1, HEIGHT + 1, powerStr, 11);
    }
    ConsoleHelper::drawBuffer(WIDTH, displayHeight, buffer);
    delete[] buffer;
}
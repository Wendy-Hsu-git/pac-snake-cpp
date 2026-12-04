#ifndef MAP_H
#define MAP_H

#include <vector>
#include <string>
#include "Point.h"
#include "Snake.h"

class Ghost;

class Map {
private:
    // Updated: Classic Pac-Man map dimensions
    static const int WIDTH = 29;
    static const int HEIGHT = 31;

    char grid[HEIGHT][WIDTH];

    std::vector<Point> foods;        // Regular pellets (beans)
    std::vector<Point> powerPellets; // Power pellets

public:
    Map();

    bool isWall(int x, int y);

    // Check food collision
    bool tryEatFood(int x, int y);
    bool tryEatPowerPellet(int x, int y);

    bool isClear();
    void updateGame();
    // Updated: Check if all pellets are cleared¡Ado not need to randomly create food
    //void updateFoods(const Snake& snake);         ******?????

    // Render map and entities
    void draw(const Snake& snake, const std::vector<Ghost>& ghosts, int score);

    int getWidth() const { return WIDTH; }
    int getHeight() const { return HEIGHT; }
};

#endif
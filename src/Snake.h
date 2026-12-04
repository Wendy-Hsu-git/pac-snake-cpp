#ifndef SNAKE_H
#define SNAKE_H

#include <vector>
#include "Point.h"

class Snake {
public:
    std::vector<Point> body;
    bool isPoweredUp;
    int powerTimer;

    // Track last move direction for ghost prediction
    int lastDx;
    int lastDy;

    Snake(int startX, int startY);

    // Returns true on success, false on self-collision
    bool moveTo(int newX, int newY);

    void grow();
    void shrink(); // Called when a ghost hits the snake body

    void enablePowerUp(int duration);
    void updatePowerUp();
};

#endif
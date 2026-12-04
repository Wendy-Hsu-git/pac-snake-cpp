#ifndef GHOST_H
#define GHOST_H

#include "Point.h"
#include "Map.h" 
#include "Snake.h"

enum GhostType {
    RED = 0,    // Chase snake head
    PINK = 1,   // Ambush ahead of head
    CYAN = 2    // Target tail
};

class Ghost {
public:
    Point pos;
    Point prevPos;
    int speedCounter;

    GhostType type;
    int colorCode;

    Ghost(int startX, int startY, GhostType type);

    void move(Map& map, const Snake& snake);
    void respawn(Map& map);
};

#endif
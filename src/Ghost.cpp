#include "Ghost.h"
#include <cstdlib> 
#include <vector>
#include <cmath>   
#include <climits> 

using namespace std;

Ghost::Ghost(int startX, int startY, GhostType t) {
    pos.x = startX;
    pos.y = startY;
    prevPos = { startX, startY };
    speedCounter = 0;
    type = t;

    // Set ghost color
    switch (type) {
    case RED:  colorCode = 12; break; // Red
    case PINK: colorCode = 13; break; // Pinky
    case CYAN: colorCode = 11; break; // Cyan
    default:   colorCode = 12; break;
    }
}

int getDistanceSq(Point p1, Point p2) {
    int dx = p1.x - p2.x;
    int dy = p1.y - p2.y;
    return dx * dx + dy * dy;
}

// Notice: Body check omitted so ghosts can pass through and hit the body

void Ghost::move(Map& map, const Snake& snake) {
    speedCounter++;
    // Slow down ghosts during power-up
    int moveThreshold = snake.isPoweredUp ? 4 : 2;
    if (speedCounter % moveThreshold != 0) {
        return;
    }

    Point target;

    if (snake.isPoweredUp) {
        // Flee mode
        target = snake.body[0];
    }
    else {
        // Chase mode
        switch (type) {
        case RED:
            target = snake.body[0];
            break;
        case PINK:
            target.x = snake.body[0].x + (snake.lastDx * 4);
            target.y = snake.body[0].y + (snake.lastDy * 4);
            break;
        case CYAN:
            if (!snake.body.empty()) target = snake.body.back();
            else target = snake.body[0];
            break;
        }
    }

    Point dirs[4] = { {0, -1}, {0, 1}, {-1, 0}, {1, 0} };
    Point bestMove = pos;
    long long bestDist = snake.isPoweredUp ? -1 : LLONG_MAX;
    bool foundMove = false;

    for (int i = 0; i < 4; i++) {
        Point nextTry = { pos.x + dirs[i].x, pos.y + dirs[i].y };

        // 1. Wall check 
        if (map.isWall(nextTry.x, nextTry.y)) continue;

        // Updated: Allow stepping onto snake body

        // 2. Prevent 180-degree reversal
        if (nextTry.x == prevPos.x && nextTry.y == prevPos.y) continue;

        int dist = getDistanceSq(nextTry, target);

        if (snake.isPoweredUp) {
            // Flee: maximize distance
            if (dist > bestDist) {
                bestDist = dist;
                bestMove = nextTry;
                foundMove = true;
            }
        }
        else {
            // Chase: minimize distance
            if (dist < bestDist) {
                bestDist = dist;
                bestMove = nextTry;
                foundMove = true;
            }
        }
    }

    // Dead-end fallback
    if (!foundMove) {
        for (int i = 0; i < 4; i++) {
            Point nextTry = { pos.x + dirs[i].x, pos.y + dirs[i].y };
            if (!map.isWall(nextTry.x, nextTry.y)) {
                bestMove = nextTry;
                foundMove = true;
                break;
            }
        }
    }

    if (foundMove) {
        prevPos = pos;
        pos = bestMove;
    }
}

void Ghost::respawn(Map& map) {
    pos = { 14, 11 };
    prevPos = { 14, 11 };
}
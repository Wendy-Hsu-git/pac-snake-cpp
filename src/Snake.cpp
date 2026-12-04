#include "Snake.h"
#include <cmath> // for abs

Snake::Snake(int startX, int startY) {
    body.push_back({ startX, startY });
    body.push_back({ startX - 1, startY });
    isPoweredUp = false;
    powerTimer = 0;
    lastDx = 1;
    lastDy = 0;
}

bool Snake::moveTo(int newX, int newY) {
    // Update movement direction
    lastDx = newX - body[0].x;
    lastDy = newY - body[0].y;

    // Ignore wrap-around jump when computing direction
    if (abs(lastDx) > 1) lastDx = (lastDx > 0) ? -1 : 1;
    if (abs(lastDy) > 1) lastDy = (lastDy > 0) ? -1 : 1;

    // Self-collision check (skipped during power-up)
    if (!isPoweredUp) {
        for (size_t i = 1; i < body.size() - 1; i++) {
            if (body[i].x == newX && body[i].y == newY) {
                return false;
            }
        }
    }

    // Move body segments
    for (size_t i = body.size() - 1; i > 0; i--) {
        body[i] = body[i - 1];
    }

    body[0].x = newX;
    body[0].y = newY;

    return true;
}

void Snake::grow() {
    body.push_back(body.back());
}

void Snake::shrink() {
    if (body.size() > 1) { // Keep at least the head
        body.pop_back();
    }
}

void Snake::enablePowerUp(int duration) {
    isPoweredUp = true;
    powerTimer = duration;
}

void Snake::updatePowerUp() {
    if (isPoweredUp) {
        powerTimer--;
        if (powerTimer <= 0) {
            isPoweredUp = false;
            powerTimer = 0;
        }
    }
}
#pragma once
#include <windows.h>
#include <iostream>
#include <vector>

class ConsoleHelper {
public:
    // Set console window size and hide cursor
    static void setupConsole() {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

        // Hide cursor to reduce flicker
        CONSOLE_CURSOR_INFO cursorInfo;
        cursorInfo.dwSize = 1;
        cursorInfo.bVisible = FALSE;
        SetConsoleCursorInfo(hOut, &cursorInfo);
    }

    // Updated: Double-buffered console output
    static void drawBuffer(int width, int height, CHAR_INFO* buffer) {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD bufferSize = { (SHORT)width, (SHORT)height };
        COORD bufferCoord = { 0, 0 };
        SMALL_RECT writeRegion = { 0, 0, (SHORT)(width - 1), (SHORT)(height - 1) };

        // Updated: Use WriteConsoleOutputA (ANSI) to avoid encoding issues
        WriteConsoleOutputA(hOut, buffer, bufferSize, bufferCoord, &writeRegion);
    }

    // Move cursor for UI text
    static void gotoXY(int x, int y) {
        COORD coord;
        coord.X = x;
        coord.Y = y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    }
};
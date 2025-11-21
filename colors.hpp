#ifndef COLORS_HPP
#define COLORS_HPP

// Detect Platform
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
static void enableANSI() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    mode |= 0x0004;
    SetConsoleMode(hOut, mode);
}
#else
static void enableANSI() {}
#endif

// Text Colors
#define BLUE    "\033[1;34m"
#define YELLOW  "\033[1;33m"
#define GREEN   "\033[1;32m"
#define RED     "\033[1;31m"
#define CYAN    "\033[1;36m"
#define WHITE   "\033[1;37m"

// Reset
#define RESET   "\033[0m"

// Styles
#define BOLD      "\033[1m"
#define UNDERLINE "\033[4m"

// UI Icons
#define TICK   "\033[1;32m✔\033[0m"
#define CROSS  "\033[1;31m✖\033[0m"

#endif


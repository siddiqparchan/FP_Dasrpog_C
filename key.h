#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#define KEY_UP    1001
#define KEY_DOWN  1002
#define KEY_ENTER '\n'

struct termios old_term;
int raw_enabled = 0;

void disable_raw_mode() { // idupin echo dan icanon
    if (raw_enabled) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_term);
        raw_enabled = 0;
    }
}

void enable_raw_mode() {
    if (!raw_enabled) {
        tcgetattr(STDIN_FILENO, &old_term);
        atexit(disable_raw_mode);
        struct termios t = old_term;
        t.c_lflag &= ~(ECHO | ICANON);
        t.c_cc[VMIN] = 1;
        t.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &t);
        raw_enabled = 1;
    }
}

int getch_linux() {
    unsigned char c;
    if (read(STDIN_FILENO, &c, 1) <= 0) return -1;
    if (c == '\r') return '\n'; // bbrp terminal pakai '\r' instead of '\n'
    if (c == '\x1b') {
        unsigned char seq[2];
        if (read(STDIN_FILENO, &seq[0], 1) <= 0) return c;
        if (read(STDIN_FILENO, &seq[1], 1) <= 0) return c;
        if (seq[0] == '[') {
            if (seq[1] == 'A') return KEY_UP;
            if (seq[1] == 'B') return KEY_DOWN;
        }
    }
    return c;
}
// flappy.c
// Compile: gcc flappy.c -o flappy.exe
// Run:    flappy.exe

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>    // kbhit(), getch()
#include <windows.h>  // Sleep(), SetConsoleCursorPosition
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define TICK_MS 80     // ms per frame (adjust game speed)
#define PIPE_SPACING 24
#define PIPE_WIDTH 3
#define GAP_SIZE 6
#define MAX_PIPES 10

typedef struct {
    int x;       // column position (0..WIDTH-1)
    int gapY;    // top of the gap (0..HEIGHT-GAP_SIZE)
    int active;
    int passed;  // whether bird has passed it (for scoring)
} Pipe;

void set_cursor_pos(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void hide_cursor() {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(out, &cursorInfo);
}

void clamp_int(int *v, int lo, int hi) {
    if (*v < lo) *v = lo;
    if (*v > hi) *v = hi;
}

int main() {
    srand((unsigned)time(NULL));
    hide_cursor();

    // Bird physics
    double birdY = HEIGHT / 2.0;
    double vel = 0.0;
    const double gravity = 0.55;
    const double flapImpulse = -6.0;
    const double terminal = 8.0;

    // Pipes
    Pipe pipes[MAX_PIPES];
    for (int i = 0; i < MAX_PIPES; ++i) pipes[i].active = 0;

    // Create initial pipe
    int nextPipeX = WIDTH + 5;
    int pipeCount = 0;

    int score = 0;
    int gameOver = 0;
    int frames = 0;

    // Main loop
    while (1) {
        // Input handling (non-blocking)
        if (kbhit()) {
            int ch = getch();
            if (ch == 'q' || ch == 'Q') {
                // quit
                break;
            }
            // space or 'w' -> flap (note: getch returns 0/224 for special keys)
            if (ch == ' ' || ch == 'w' || ch == 'W' || ch == 72) {
                vel = flapImpulse;
            }
            // If game over, press 'r' to restart
            if (gameOver && (ch == 'r' || ch == 'R')) {
                // reset game
                birdY = HEIGHT / 2.0; vel = 0.0; score = 0; gameOver = 0; frames = 0;
                for (int i = 0; i < MAX_PIPES; ++i) pipes[i].active = 0;
                nextPipeX = WIDTH + 5;
            }
        }

        if (!gameOver) {
            // physics
            vel += gravity;
            if (vel > terminal) vel = terminal;
            birdY += vel * 0.1; // scaled timestep
            if (birdY < 0) { birdY = 0; vel = 0; }
            if (birdY > HEIGHT - 1) { birdY = HEIGHT - 1; vel = 0; gameOver = 1; }

            // spawn pipes periodically
            if (frames % (PIPE_SPACING / (TICK_MS/20 + 1)) == 0) {
                // find free pipe slot
                for (int i = 0; i < MAX_PIPES; ++i) {
                    if (!pipes[i].active) {
                        pipes[i].active = 1;
                        pipes[i].x = WIDTH;
                        pipes[i].gapY = 2 + rand() % (HEIGHT - GAP_SIZE - 4);
                        pipes[i].passed = 0;
                        break;
                    }
                }
            }

            // move pipes left
            for (int i = 0; i < MAX_PIPES; ++i) {
                if (pipes[i].active) {
                    pipes[i].x -= 1;
                    // scoring
                    if (!pipes[i].passed && pipes[i].x + PIPE_WIDTH < 10) { // bird x at ~10
                        pipes[i].passed = 1;
                        score++;
                    }
                    if (pipes[i].x + PIPE_WIDTH < 0) pipes[i].active = 0;
                }
            }

            // collision with pipes?
            for (int i = 0; i < MAX_PIPES; ++i) {
                if (!pipes[i].active) continue;
                int birdX = 10; // fixed horizontal position of bird
                if (birdX >= pipes[i].x && birdX < pipes[i].x + PIPE_WIDTH) {
                    int by = (int)(birdY + 0.5);
                    if (by < pipes[i].gapY || by >= pipes[i].gapY + GAP_SIZE) {
                        gameOver = 1;
                    }
                }
            }
        }

        // render
        // build a buffer of HEIGHT x WIDTH
        char buf[HEIGHT][WIDTH+1];
        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) buf[y][x] = ' ';
            buf[y][WIDTH] = 0;
        }

        // draw border top/bottom
        for (int x = 0; x < WIDTH; ++x) { buf[0][x] = '-'; buf[HEIGHT-1][x] = '-'; }

        // draw pipes
        for (int i = 0; i < MAX_PIPES; ++i) {
            if (!pipes[i].active) continue;
            for (int w = 0; w < PIPE_WIDTH; ++w) {
                int px = pipes[i].x + w;
                if (px < 0 || px >= WIDTH) continue;
                for (int y = 1; y < HEIGHT-1; ++y) {
                    if (y < pipes[i].gapY || y >= pipes[i].gapY + GAP_SIZE) buf[y][px] = '#';
                }
            }
        }

        // draw bird
        int birdX = 10;
        int birdYint = (int)(birdY + 0.5);
        clamp_int(&birdYint, 1, HEIGHT-2);
        buf[birdYint][birdX] = 'O';

        // HUD
        char hud[80];
        if (!gameOver) sprintf(hud, " Score: %d   (Space to flap)   Press Q to quit", score);
        else sprintf(hud, " GAME OVER! Score: %d   Press R to restart or Q to quit", score);

        // print to console at top-left
        set_cursor_pos(0,0);
        for (int y = 0; y < HEIGHT; ++y) {
            printf("%s\n", buf[y]);
        }
        printf("%s\n", hud);

        // advance frame
        frames++;
        Sleep(TICK_MS + 150);
    }

    // restore cursor visible
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.bVisible = TRUE;
    cursorInfo.dwSize = 1;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);

    return 0;
}

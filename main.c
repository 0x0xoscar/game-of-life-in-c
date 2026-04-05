#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define HEIGHT 25
#define WIDTH 50

char grid[HEIGHT][WIDTH] = { 0 };

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = '-';
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int row, int column) {
    int alive = 0;
   
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            
            int new_row = row + i;
            int new_column = column + j;

            if (new_row >= 0 && new_row < HEIGHT &&
                new_column >= 0 && new_column < WIDTH) {
                    if (grid[new_row][new_column] == '#') {
                        alive++;
                    }
            }
        }
    }
    return alive;
}

void update_grid() {
    char new_grid[HEIGHT][WIDTH] = { 0 };

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive = count_neighbors(i, j);
            if (grid[i][j] == '#') {
                if (alive < 2 || alive  > 3) {
                    new_grid[i][j] = '-';
                } else {
                    new_grid[i][j] = '#';
                }
            } else {
                if (alive == 3) {
                    new_grid[i][j] = '#';
                } else {
                    new_grid[i][j] = '-';
                }
            }
        }
    }
 
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

void seed_random() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? '#' : '-';
        }
    }
}

int main() {

    init_grid();
    seed_random();

    while (1) {
        print_grid();
        usleep(150 * 1000);
        update_grid();
        system("clear");
    }

}
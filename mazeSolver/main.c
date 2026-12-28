#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>

#define ROWS 9
#define COLS 11

#define CELL_SIZE 60

#define SCREEN_WIDTH  760
#define SCREEN_HEIGHT 720

char maze[ROWS][COLS + 1] = {
    "###########",
    "#S#       #",
    "# # ##### #",
    "#   #     #",
    "### # ### #",
    "#         #",
    "# ####### #",
    "#        E#",
    "###########"
};



int main()
{

    printf("Main file running.");


    return 0; 
}
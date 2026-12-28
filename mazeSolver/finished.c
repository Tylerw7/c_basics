#include "raylib.h"
#include <stdbool.h>

#define ROWS 9
#define COLS 11
#define CELL_SIZE 60

#define SCREEN_WIDTH 760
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

// -------------------------
// Data structures
// -------------------------

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    Position items[ROWS * COLS];
    int front;
    int rear;
} Queue;

typedef enum {
    UNVISITED,
    QUEUED,
    EXPLORED,
    PATH
} CellState;

// -------------------------
// Global state
// -------------------------

CellState state[ROWS][COLS];

Position parent[ROWS][COLS];

Queue queue = {0};

Position start;
Position end;

bool solved = false;
bool no_path = false;

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

// -------------------------
// Queue
// -------------------------

void enqueue(Queue *q, Position pos)
{
    q->items[q->rear++] = pos;
}

Position dequeue(Queue *q)
{
    return q->items[q->front++];
}

bool is_empty(Queue *q)
{
    return q->front == q->rear;
}

// -------------------------
// Maze functions
// -------------------------

void find_positions(void)
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (maze[r][c] == 'S')
                start = (Position){r, c};

            if (maze[r][c] == 'E')
                end = (Position){r, c};
        }
    }
}

bool is_valid(int r, int c)
{
    return r >= 0 &&
           r < ROWS &&
           c >= 0 &&
           c < COLS &&
           maze[r][c] != '#' &&
           state[r][c] == UNVISITED;
}

// -------------------------
// BFS algorithm
// -------------------------

void bfs_step(void)
{
    if (is_empty(&queue))
    {
        no_path = true;
        return;
    }

    Position current = dequeue(&queue);

    state[current.row][current.col] = EXPLORED;

    if (current.row == end.row &&
        current.col == end.col)
    {
        solved = true;
        return;
    }

    for (int i = 0; i < 4; i++)
    {
        int r = current.row + dr[i];
        int c = current.col + dc[i];

        if (is_valid(r, c))
        {
            Position next = {r, c};

            state[r][c] = QUEUED;

            parent[r][c] = current;

            enqueue(&queue, next);
        }
    }
}

// -------------------------
// Shortest path
// -------------------------

void reconstruct_path(void)
{
    Position current = end;

    while (current.row != start.row ||
           current.col != start.col)
    {
        state[current.row][current.col] = PATH;

        current = parent[current.row][current.col];
    }
}

// -------------------------
// Reset
// -------------------------

void reset_solver(void)
{
    queue.front = 0;
    queue.rear = 0;

    solved = false;
    no_path = false;

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            state[r][c] = UNVISITED;
        }
    }

    find_positions();

    state[start.row][start.col] = QUEUED;

    enqueue(&queue, start);
}

// -------------------------
// Rendering
// -------------------------

void draw_maze(void)
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            int x = 50 + c * CELL_SIZE;
            int y = 90 + r * CELL_SIZE;

            Color color = (Color){235, 239, 245, 255};

            if (maze[r][c] == '#')
                color = (Color){35, 45, 60, 255};

            else if (state[r][c] == QUEUED)
                color = SKYBLUE;

            else if (state[r][c] == EXPLORED)
                color = BLUE;

            else if (state[r][c] == PATH)
                color = GOLD;

            if (maze[r][c] == 'S')
                color = GREEN;

            if (maze[r][c] == 'E')
                color = RED;

            DrawRectangle(
                x, y,
                CELL_SIZE - 2,
                CELL_SIZE - 2,
                color
            );

            if (maze[r][c] == 'S' ||
                maze[r][c] == 'E')
            {
                char label[2] = {maze[r][c], '\0'};

                DrawText(label, x + 20, y + 15,
                         30, WHITE);
            }
        }
    }
}

// -------------------------
// Main
// -------------------------

int maintwo(void)
{
    InitWindow(
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        "Maze Solver - BFS"
    );

    SetTargetFPS(60);

    reset_solver();

    float timer = 0.0f;
    float interval = 0.08f;

    bool paused = false;

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_R))
        {
            reset_solver();
            timer = 0.0f;
            paused = false;
        }

        if (IsKeyPressed(KEY_SPACE))
            paused = !paused;

        if (!paused && !solved && !no_path)
        {
            timer += GetFrameTime();

            if (timer >= interval)
            {
                bfs_step();
                timer = 0.0f;

                if (solved)
                    reconstruct_path();
            }
        }

        BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawText("BFS Maze Solver",
                 50, 25, 32, DARKGRAY);

        draw_maze();

        DrawText("SPACE: Pause   R: Restart",
                 50, 645, 20, DARKGRAY);

        if (solved)
            DrawText("Shortest path found!",
                     50, 675, 20, DARKGREEN);

        if (no_path)
            DrawText("No path exists.",
                     50, 675, 20, RED);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
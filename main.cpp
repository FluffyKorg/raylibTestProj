
#include "raylib.h"
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>

struct Node {
    int x, y;
    float g, h, f;
    Node* parent;
    bool obstacle = false;
    bool closed = false;
    bool open = false;
    Node(int x = 0, int y = 0) : x(x), y(y), g(0), h(0), f(0), parent(nullptr) {}
};

float heuristic(int x1, int y1, int x2, int y2) {
    return std::abs(x1 - x2) + std::abs(y1 - y2);
}

std::vector<Node*> reconstructPath(Node* endNode) {
    std::vector<Node*> path;
    while (endNode) {
        path.push_back(endNode);
        endNode = endNode->parent;
    }
    std::reverse(path.begin(), path.end());
    return path;
}

int main() {
    const int cellSize = 30;
    const int cols = 20;
    const int rows = 20;
    const int screenWidth = cols * cellSize;
    const int screenHeight = rows * cellSize;

    InitWindow(screenWidth, screenHeight, "A* Pathfinding Visualization (Raylib)");
    SetTargetFPS(60);

    std::vector<std::vector<Node>> grid(rows, std::vector<Node>(cols));
    for (int y = 0; y < rows; y++)
        for (int x = 0; x < cols; x++)
            grid[y][x] = Node(x, y);

    Node* start = &grid[0][0];
    Node* goal = &grid[rows - 1][cols - 1];
    std::vector<Node*> openSet;
    std::vector<Node*> path;
    bool pathFound = false;

    while (!WindowShouldClose()) {
        //  User Input 
        Vector2 mouse = GetMousePosition();
        int mx = mouse.x / cellSize;
        int my = mouse.y / cellSize;

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            if (mx >= 0 && mx < cols && my >= 0 && my < rows)
                grid[my][mx].obstacle = true;
        }
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            if (mx >= 0 && mx < cols && my >= 0 && my < rows)
                grid[my][mx].obstacle = false;
        }
        if (IsKeyPressed(KEY_ONE)) {
            if (mx >= 0 && mx < cols && my >= 0 && my < rows)
            start = &grid[my][mx];
        }
        if (IsKeyPressed(KEY_TWO)) {
            if (mx >= 0 && mx < cols && my >= 0 && my < rows)
            goal = &grid[my][mx];
        }

        // A*
        if (IsKeyPressed(KEY_SPACE)) {
            for (auto& row : grid)
                for (auto& n : row)
                    n.open = n.closed = false, n.parent = nullptr;

            pathFound = false;
            openSet.clear();
            openSet.push_back(start);

            while (!openSet.empty()) {
                auto currentIt = std::min_element(openSet.begin(), openSet.end(),
                    [](Node* a, Node* b) { return a->f < b->f; });
                Node* current = *currentIt;

                if (current == goal) {
                    path = reconstructPath(goal);
                    pathFound = true;
                    break;
                }

                openSet.erase(currentIt);
                current->closed = true;

                std::vector<Vector2> dirs = { {1,0},{-1,0},{0,1},{0,-1} };
                for (auto d : dirs) {
                    int nx = current->x + d.x;
                    int ny = current->y + d.y;

                    if (nx < 0 || ny < 0 || nx >= cols || ny >= rows) continue;
                    Node* neighbor = &grid[ny][nx];
                    if (neighbor->obstacle || neighbor->closed) continue;

                    float tentative_g = current->g + 1.0f;
                    bool inOpen = neighbor->open;

                    if (!inOpen || tentative_g < neighbor->g) {
                        neighbor->parent = current;
                        neighbor->g = tentative_g;
                        neighbor->h = heuristic(nx, ny, goal->x, goal->y);
                        neighbor->f = neighbor->g + neighbor->h;
                        if (!inOpen) {
                            openSet.push_back(neighbor);
                            neighbor->open = true;
                        }
                    }
                }
            }
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (int y = 0; y < rows; y++) {
            for (int x = 0; x < cols; x++) {
                Node& n = grid[y][x];
                Color color = LIGHTGRAY;
                if (n.obstacle) color = BLACK;
                else if (n.closed) color = PINK;
                else if (n.open) color = YELLOW;
                else if (&n == start) color = BLUE;
                else if (&n == goal) color = RED;

                DrawRectangle(x * cellSize, y * cellSize, cellSize - 1, cellSize - 1, color);
            }
        }

        if (pathFound) {
            for (auto n : path)
                DrawRectangle(n->x * cellSize, n->y * cellSize, cellSize - 1, cellSize - 1, GREEN);
        }

        DrawText("Left Click: Add walls | Right Click: Remove | Space: Start A*", 10, 10, 15, BLACK);
        DrawText("1: Change Etart Pos | 2: Change End Pos", 10, 30, 15, BLACK);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
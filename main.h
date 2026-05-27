#ifndef MAIN_H
#define MAIN_H
#include <SDL2/SDL.h>
#include <vector>
#include <queue>
#include <stack>
#include "ui.h"
using namespace std;

const int ENEMY_MOVE_MS = 450;

struct Pos {
    int row, col;
    Pos(int r=0, int c=0) : row(r), col(c) {}
    bool operator==(const Pos& o) const { return row==o.row && col==o.col; }
    bool operator!=(const Pos& o) const { return !(*this==o); }
};

struct GameState {
    vector<vector<char>> grid;
    Pos playerPos;
    vector<Pos> enemyPositions;
    stack<Pos> moveHistory;
    int score, coins, lives;
    bool gameOver, won;
    GameState() : score(0), coins(0), lives(3), gameOver(false), won(false) {}
};

// Game logic function declarations
void initGame(GameState& gs);
Pos  bfsNextStep(const vector<vector<char>>& grid, Pos start, Pos target);
void movePlayer(GameState& gs, int dRow, int dCol);
void moveEnemies(GameState& gs);
void checkCollisions(GameState& gs);

#endif
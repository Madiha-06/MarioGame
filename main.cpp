#include "main.h"
#include "ui.h"

// GAME INIT
void initGame(GameState& gs) {
    gs.score=0; gs.coins=0; gs.lives=3;
    gs.gameOver=false; gs.won=false;
    while (!gs.moveHistory.empty()) {gs.moveHistory.pop();}
    gs.grid.assign(ROWS, vector<char>(COLS, EMPTY));

    for (int c=2;  c<=6;  c++) gs.grid[3][c]  = WALL;
    for (int c=9;  c<=14; c++) gs.grid[5][c]  = WALL;
    for (int c=1;  c<=5;  c++) gs.grid[8][c]  = WALL;
    for (int c=15; c<=18; c++) gs.grid[8][c]  = WALL;
    for (int c=7;  c<=12; c++) gs.grid[10][c] = WALL;
    for (int r=1;  r<=4;  r++) gs.grid[r][16] = WALL;
    gs.grid[6][3]=WALL; gs.grid[6][4]=WALL;
    gs.grid[7][3]=WALL; gs.grid[7][4]=WALL;

    vector<Pos> coins = {{1,3},{2,9},{4,12},{4,2},{7,17},{9,1},{0,10},{11,15},{6,7},{2,17}};
    for (auto& p : coins) gs.grid[p.row][p.col] = COIN;

    gs.grid[0][COLS-1] = GOAL;
    gs.playerPos = Pos(ROWS-1, 0);
    gs.grid[gs.playerPos.row][gs.playerPos.col] = PLAYER;
    gs.enemyPositions = { Pos(1,15), Pos(11,15) };
    for (auto& e : gs.enemyPositions) gs.grid[e.row][e.col] = ENEMY;
}

// BFS PATHFINDING 
Pos bfsNextStep(const vector<vector<char>>& grid, Pos start, Pos target) {
    if (start == target) return start;
    vector<vector<bool>> visited(ROWS, vector<bool>(COLS, false));
    vector<vector<Pos>>  parent (ROWS, vector<Pos>(COLS, Pos(-1,-1)));
    queue<Pos> q;
    q.push(start);
    visited[start.row][start.col] = true;
    int dr[]={-1,1,0,0}, dc[]={0,0,-1,1};
    bool found = false;
    while (!q.empty() && !found) {
        Pos cur = q.front(); q.pop();
        for (int i=0; i<4; i++) {
            int nr=cur.row+dr[i], nc=cur.col+dc[i];
            if (nr<0||nr>=ROWS||nc<0||nc>=COLS) continue;
            if (grid[nr][nc]==WALL) continue;
            if (visited[nr][nc]) continue;
            visited[nr][nc]=true; parent[nr][nc]=cur;
            if (nr==target.row && nc==target.col) { found=true; break; }
            q.push(Pos(nr,nc));
        }
    }
    if (!found) return start;
    Pos step = target;
    while (parent[step.row][step.col] != start) {
        Pos p = parent[step.row][step.col];
        if (p.row==-1) return start;
        step = p;
    }
    return step;
}

// PLAYER MOVEMENT 
void movePlayer(GameState& gs, int dRow, int dCol) {
    int nr=gs.playerPos.row+dRow, nc=gs.playerPos.col+dCol;
    if (nr<0||nr>=ROWS||nc<0||nc>=COLS) return;
    if (gs.grid[nr][nc]==WALL) return;
    if (gs.grid[nr][nc]==COIN) { gs.score+=10; gs.coins++; }
    if (gs.grid[nr][nc]==GOAL) { gs.score+=100; gs.won=gs.gameOver=true; }
    gs.moveHistory.push(gs.playerPos);
    gs.grid[gs.playerPos.row][gs.playerPos.col] = EMPTY;
    gs.playerPos = Pos(nr,nc);
    gs.grid[nr][nc] = PLAYER;
}

// ENEMY MOVEMENT
void moveEnemies(GameState& gs) {
    for (int i=0; i<(int)gs.enemyPositions.size(); i++) {
        Pos& ep = gs.enemyPositions[i];
        gs.grid[ep.row][ep.col] = EMPTY;
        Pos next = bfsNextStep(gs.grid, ep, gs.playerPos);
        bool blocked=false;
        for (int j=0; j<(int)gs.enemyPositions.size(); j++)
          if (i!=j && gs.enemyPositions[j]==next) { blocked=true; break; }
        ep = blocked ? ep : next;
        gs.grid[ep.row][ep.col] = ENEMY;
    }
}

// COLLISION CHECK
void checkCollisions(GameState& gs) {
    for (const Pos& ep : gs.enemyPositions) {
        if (gs.playerPos==ep) {
            gs.lives--;
            if (gs.lives<=0) { gs.gameOver=true; gs.won=false; return; }
            gs.grid[gs.playerPos.row][gs.playerPos.col] = EMPTY;
            gs.playerPos = Pos(ROWS-1,0);
            gs.grid[ROWS-1][0] = PLAYER;
            while (!gs.moveHistory.empty()) gs.moveHistory.pop();
            return;
        }
    }
}

// MAIN
int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO)!=0) return 1;

    SDL_Window* window = SDL_CreateWindow("CB Mario Game - SDL2",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIN_W, WIN_H, SDL_WINDOW_SHOWN);
    if (!window) { SDL_Quit(); return 1; }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) { SDL_DestroyWindow(window); SDL_Quit(); return 1; }

    GameState gs;
    initGame(gs);

    Uint32 lastEnemyMove = SDL_GetTicks();
    int animTick = 0;
    bool running = true;

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type==SDL_QUIT) running=false;
            if (event.type==SDL_KEYDOWN) {
                SDL_Keycode key = event.key.keysym.sym;
                if (!gs.gameOver) {
                    if (key==SDLK_UP   ||key==SDLK_w) movePlayer(gs,-1, 0);
                    if (key==SDLK_DOWN ||key==SDLK_s) movePlayer(gs, 1, 0);
                    if (key==SDLK_LEFT ||key==SDLK_a) movePlayer(gs, 0,-1);
                    if (key==SDLK_RIGHT||key==SDLK_d) movePlayer(gs, 0, 1);
                    checkCollisions(gs);
                }
                if (key==SDLK_r)      initGame(gs);
                if (key==SDLK_ESCAPE) running=false;
            }
        }
        Uint32 now = SDL_GetTicks();
        if (!gs.gameOver && (now-lastEnemyMove)>=(Uint32)ENEMY_MOVE_MS) {
            moveEnemies(gs);
            checkCollisions(gs);
            lastEnemyMove = now;
        }
        animTick = (animTick+1) % 120;
        render(renderer, gs, animTick);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
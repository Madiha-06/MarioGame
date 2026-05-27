#include "ui.h"
#include "main.h"  // for GameState

void setColor(SDL_Renderer* r, Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha) {
    SDL_SetRenderDrawColor(r, red, green, blue, alpha);
}

void fillRect(SDL_Renderer* r, int x, int y, int w, int h,
              Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha) {
    SDL_SetRenderDrawColor(r, red, green, blue, alpha);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderFillRect(r, &rect);
}

void drawRect(SDL_Renderer* r, int x, int y, int w, int h,
              Uint8 red, Uint8 green, Uint8 blue) {
    SDL_SetRenderDrawColor(r, red, green, blue, 255);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderDrawRect(r, &rect);
}

void fillCircle(SDL_Renderer* r, int cx, int cy, int radius,
                Uint8 red, Uint8 green, Uint8 blue) {
    SDL_SetRenderDrawColor(r, red, green, blue, 255);
    for (int dy = -radius; dy <= radius; dy++) {
        int dx = (int)sqrt((double)(radius*radius - dy*dy));
        SDL_RenderDrawLine(r, cx-dx, cy+dy, cx+dx, cy+dy);
    }
}

void drawDigit(SDL_Renderer* r, int digit, int x, int y, int size,
               Uint8 red, Uint8 green, Uint8 blue) {
    int w = size;
    int h = size * 2;
    int t = size / 3;
    bool seg[10][7] = {
        {1,1,1,0,1,1,1},{0,0,1,0,0,1,0},{1,0,1,1,1,0,1},
        {1,0,1,1,0,1,1},{0,1,1,1,0,1,0},{1,1,0,1,0,1,1},
        {1,1,0,1,1,1,1},{1,0,1,0,0,1,0},{1,1,1,1,1,1,1},{1,1,1,1,0,1,1}
    };
    if (digit < 0 || digit > 9) return;
    if (seg[digit][0]) fillRect(r, x,     y,       w, t, red, green, blue);
    if (seg[digit][1]) fillRect(r, x,     y,       t, h, red, green, blue);
    if (seg[digit][2]) fillRect(r, x+w-t, y,       t, h, red, green, blue);
    if (seg[digit][3]) fillRect(r, x,     y+h-t,   w, t, red, green, blue);
    if (seg[digit][4]) fillRect(r, x,     y+h,     t, h, red, green, blue);
    if (seg[digit][5]) fillRect(r, x+w-t, y+h,     t, h, red, green, blue);
    if (seg[digit][6]) fillRect(r, x,     y+h*2-t, w, t, red, green, blue);
}

void drawNumber(SDL_Renderer* r, int number, int x, int y, int size,
                Uint8 red, Uint8 green, Uint8 blue) {
    if (number == 0) { drawDigit(r, 0, x, y, size, red, green, blue); return; }
    vector<int> digits;
    int n = number;
    while (n > 0) { digits.push_back(n % 10); n /= 10; }
    int spacing = size + size/2;
    int startX = x;
    for (int i = (int)digits.size()-1; i >= 0; i--) {
        drawDigit(r, digits[i], startX, y, size, red, green, blue);
        startX += spacing;
    }
}

void drawMario(SDL_Renderer* r, int x, int y) {
    int s = TILE_SIZE, p = s/8;
    fillRect(r, x+p*2, y+p,      s-p*4, p*2,   220, 50,  50);
    fillRect(r, x+p,   y+p*3,    s-p*2, p*3,   255, 200, 130);
    fillRect(r, x+p*2, y+p*3+2,  p,     p,     30,  30,  30);
    fillRect(r, x+s-p*3,y+p*3+2, p,     p,     30,  30,  30);
    fillRect(r, x+p,   y+p*5,    s-p*2, p,     100, 60,  20);
    fillRect(r, x+p,   y+p*6,    s-p*2, p*3,   50,  80,  200);
    fillRect(r, x+p*3, y+p*6+2,  p,     p,     200, 200, 255);
    fillRect(r, x+s-p*4,y+p*6+2, p,     p,     200, 200, 255);
    fillRect(r, x+p,   y+p*8+p,  p*3,   p*2,   220, 50,  50);
    fillRect(r, x+s-p*4,y+p*8+p, p*3,   p*2,   220, 50,  50);
    fillRect(r, x,     y+p*9+p,  p*3+p, p,     80,  40,  10);
    fillRect(r, x+s-p*4,y+p*9+p, p*3+p, p,     80,  40,  10);
}

void drawGoomba(SDL_Renderer* r, int x, int y) {
    int s = TILE_SIZE, p = s/8;
    fillRect(r, x+p,    y+p*2,   s-p*2, s-p*4, 160, 80,  20);
    fillRect(r, x+p*2,  y+p,     s-p*4, p*3,   120, 60,  10);
    fillRect(r, x+p*2,  y+p*2,   p*2,   p,     255, 255, 255);
    fillRect(r, x+s-p*4,y+p*2,   p*2,   p,     255, 255, 255);
    fillRect(r, x+p*2+2,y+p*2+2, p,     p,     10,  10,  10);
    fillRect(r, x+s-p*3,y+p*2+2, p,     p,     10,  10,  10);
    SDL_SetRenderDrawColor(r, 60, 20, 5, 255);
    SDL_RenderDrawLine(r, x+p*2,   y+p*2-2, x+p*4,   y+p*2+2);
    SDL_RenderDrawLine(r, x+s-p*4, y+p*2+2, x+s-p*2, y+p*2-2);
    fillRect(r, x+p,    y+s-p*3,  p*3,   p*2,   80,  40,  10);
    fillRect(r, x+s-p*4,y+s-p*3,  p*3,   p*2,   80,  40,  10);
}

void drawCoin(SDL_Renderer* r, int x, int y, int tick) {
    int s = TILE_SIZE, cx = x+s/2, cy = y+s/2;
    int rad = s/3 - 2 + (tick % 20 < 10 ? 1 : 0);
    fillCircle(r, cx,   cy,   rad,     255, 200, 0);
    fillCircle(r, cx-2, cy-2, rad/2,   255, 235, 100);
    SDL_SetRenderDrawColor(r, 200, 150, 0, 255);
    SDL_RenderDrawLine(r, cx, cy-rad+2, cx, cy+rad-2);
    SDL_RenderDrawLine(r, cx-rad+2, cy, cx+rad-2, cy);
}

void drawFlag(SDL_Renderer* r, int x, int y) {
    int s = TILE_SIZE;
    fillRect(r, x+s/2-2, y+4,   4,     s-8, 180, 180, 180);
    fillRect(r, x+s/2+2, y+6,   s/2-8, 16,  50,  230, 100);
    fillCircle(r, x+s/2+8, y+14, 4,    255, 255, 100);
    fillRect(r, x+4,     y+s-8, s-8,   6,   140, 100, 40);
}

void drawWall(SDL_Renderer* r, int x, int y) {
    int s = TILE_SIZE;
    fillRect(r, x, y, s, s, 60, 100, 200);
    SDL_SetRenderDrawColor(r, 30, 60, 150, 255);
    SDL_RenderDrawLine(r, x,      y+s/2, x+s,    y+s/2);
    SDL_RenderDrawLine(r, x+s/4,  y,     x+s/4,  y+s/2);
    SDL_RenderDrawLine(r, x+3*s/4,y,     x+3*s/4,y+s/2);
    SDL_RenderDrawLine(r, x+s/2,  y+s/2, x+s/2,  y+s);
    SDL_SetRenderDrawColor(r, 20, 40, 120, 255);
    SDL_Rect wr = {x, y, s, s};
    SDL_RenderDrawRect(r, &wr);
}

void drawHUD(SDL_Renderer* r, const GameState& gs) {
    fillRect(r, 0, 0, WIN_W, HUD_H, 20, 20, 50);
    SDL_SetRenderDrawColor(r, 80, 80, 160, 255);
    SDL_RenderDrawLine(r, 0, HUD_H-1, WIN_W, HUD_H-1);
    fillRect(r, 10, 10, 8, 8, 255, 200, 50);
    fillRect(r, 10, 22, 8, 8, 255, 200, 50);
    fillRect(r, 10, 34, 8, 8, 255, 200, 50);
    drawNumber(r, gs.score, 28, 8, 10, 255, 220, 50);
    fillCircle(r, WIN_W/2, HUD_H/2, 10, 255, 200, 0);
    drawNumber(r, gs.coins, WIN_W/2+16, HUD_H/2-8, 8, 255, 220, 50);
    int hx = WIN_W - 200;
    for (int i = 0; i < gs.lives; i++) {
        fillCircle(r, hx+i*35+6,  18, 7, 230, 50, 50);
        fillCircle(r, hx+i*35+18, 18, 7, 230, 50, 50);
        for (int dy = 0; dy < 10; dy++) {
            int hw = 14 - dy;
            fillRect(r, hx+i*35+12-hw/2, 22+dy, hw, 1, 230, 50, 50);
        }
    }
    fillRect(r, 10,  HUD_H-18, 12, 12, 80,  80,  200);
    fillRect(r, 26,  HUD_H-18, 12, 12, 80,  80,  200);
    fillRect(r, 42,  HUD_H-18, 12, 12, 80,  80,  200);
    fillRect(r, 58,  HUD_H-18, 12, 12, 80,  80,  200);
    fillRect(r, 80,  HUD_H-18, 30, 12, 50,  150, 50);
    fillRect(r, 120, HUD_H-18, 30, 12, 150, 50,  50);
}

void drawEndScreen(SDL_Renderer* r, const GameState& gs, int tick) {
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 170);
    SDL_Rect full = {0, 0, WIN_W, WIN_H};
    SDL_RenderFillRect(r, &full);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    int bx = WIN_W/2-160, by = WIN_H/2-80;
    fillRect(r, bx, by, 320, 160, 15, 15, 40);
    if (gs.won) {
        drawRect(r, bx, by, 320, 160, 50, 230, 100);
        for (int i = 0; i < 5; i++) {
            int sx = bx+30+i*55;
            int sy = by+20+(tick/10%2==i%2?-4:0);
            fillCircle(r, sx, sy, 10, 255, 220, 50);
        }
        fillRect(r, bx+60,  by+50, 200, 15, 50, 230, 100);
        fillRect(r, bx+60,  by+70, 200, 15, 50, 230, 100);
        fillRect(r, bx+100, by+50, 15,  35, 50, 230, 100);
        drawNumber(r, gs.score, bx+80, by+90, 12, 255, 220, 50);
    } else {
        drawRect(r, bx, by, 320, 160, 230, 50, 50);
        fillRect(r, bx+60, by+40, 200, 15, 230, 50, 50);
        fillRect(r, bx+60, by+60, 200, 15, 230, 50, 50);
        fillRect(r, bx+60, by+80, 200, 15, 230, 50, 50);
        drawNumber(r, gs.score, bx+80, by+100, 12, 255, 220, 50);
    }
    fillRect(r, bx+100, by+130, 30, 12, 50, 150, 50);
}

void render(SDL_Renderer* r, const GameState& gs, int tick) {
    SDL_SetRenderDrawColor(r, 10, 10, 25, 255);
    SDL_RenderClear(r);
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            int px = col * TILE_SIZE;
            int py = row * TILE_SIZE + HUD_H;
            char cell = gs.grid[row][col];
            fillRect(r, px+1, py+1, TILE_SIZE-2, TILE_SIZE-2, 18, 18, 40);
            switch (cell) {
                case WALL:   drawWall(r, px, py);       break;
                case PLAYER: drawMario(r, px, py);      break;
                case ENEMY:  drawGoomba(r, px, py);     break;
                case COIN:   drawCoin(r, px, py, tick); break;
                case GOAL:   drawFlag(r, px, py);       break;
                default: break;
            }
            SDL_SetRenderDrawColor(r, 25, 25, 55, 255);
            SDL_RenderDrawLine(r, px, py, px+TILE_SIZE, py);
            SDL_RenderDrawLine(r, px, py, px, py+TILE_SIZE);
        }
    }
    drawHUD(r, gs);
    if (gs.gameOver) drawEndScreen(r, gs, tick);
    SDL_RenderPresent(r);
}
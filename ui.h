#ifndef UI_H
#define UI_H
#include <SDL2/SDL.h>
#include <vector>
#include <cmath>
using namespace std;

// Constants
const int ROWS      = 12;
const int COLS      = 20;
const int TILE_SIZE = 48;
const int HUD_H     = 60;
const int WIN_W     = COLS * TILE_SIZE;
const int WIN_H     = ROWS * TILE_SIZE + HUD_H;

const char EMPTY  = '.';
const char WALL   = '#';
const char PLAYER = 'M';
const char ENEMY  = 'E';
const char COIN   = 'C';
const char GOAL   = 'G';

// GameState forward declaration
struct GameState;

// Helper drawing functions
void setColor(SDL_Renderer* r, Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha = 255);
void fillRect(SDL_Renderer* r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha = 255);
void drawRect(SDL_Renderer* r, int x, int y, int w, int h, Uint8 red, Uint8 green, Uint8 blue);
void fillCircle(SDL_Renderer* r, int cx, int cy, int radius, Uint8 red, Uint8 green, Uint8 blue);

// Digit/number drawing
void drawDigit(SDL_Renderer* r, int digit, int x, int y, int size, Uint8 red, Uint8 green, Uint8 blue);
void drawNumber(SDL_Renderer* r, int number, int x, int y, int size, Uint8 red, Uint8 green, Uint8 blue);

// Sprite drawing
void drawMario(SDL_Renderer* r, int x, int y);
void drawGoomba(SDL_Renderer* r, int x, int y);
void drawCoin(SDL_Renderer* r, int x, int y, int tick);
void drawFlag(SDL_Renderer* r, int x, int y);
void drawWall(SDL_Renderer* r, int x, int y);

// HUD and screens
void drawHUD(SDL_Renderer* r, const GameState& gs);
void drawEndScreen(SDL_Renderer* r, const GameState& gs, int tick);
void render(SDL_Renderer* r, const GameState& gs, int tick);

#endif
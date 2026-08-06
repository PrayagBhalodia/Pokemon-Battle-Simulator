#include "gameWindow.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include <string>
#include <cmath>
using namespace std;

static const int WINDOW_WIDTH  = 900;
static const int WINDOW_HEIGHT = 540;
static const char* FONT_PATH = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";

//UTF-8 so symbols like the gender sign and cursor triangle render.
static void drawText(SDL_Renderer* renderer, TTF_Font* font,
                     const string& text, int x, int y, SDL_Color color){
    if(!font) return;
    SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(), color);
    if(!surface) return;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect dst = { x, y, surface->w, surface->h };
    SDL_FreeSurface(surface);
    SDL_RenderCopy(renderer, texture, nullptr, &dst);
    SDL_DestroyTexture(texture);
}

static SDL_Texture* loadTexture(SDL_Renderer* renderer, const string& path){
    SDL_Texture* tex = IMG_LoadTexture(renderer, path.c_str());
    if(!tex) cout << "IMG_LoadTexture failed (" << path << "): " << IMG_GetError() << endl;
    return tex;
}

static void drawSprite(SDL_Renderer* renderer, SDL_Texture* tex, int x, int y, int w, int h){
    SDL_Rect dst = { x, y, w, h };
    if(tex) SDL_RenderCopy(renderer, tex, nullptr, &dst);
}

//Three nested rects: dark outer outline, a mid (gold/cream) border, then the fill --
//approximates the GBA info-box look.
static void drawPanel3(SDL_Renderer* renderer, int x, int y, int w, int h,
                       SDL_Color fill, SDL_Color mid, SDL_Color outer){
    SDL_Rect r0 = { x, y, w, h };
    SDL_SetRenderDrawColor(renderer, outer.r, outer.g, outer.b, 255); SDL_RenderFillRect(renderer, &r0);
    SDL_Rect r1 = { x+3, y+3, w-6, h-6 };
    SDL_SetRenderDrawColor(renderer, mid.r, mid.g, mid.b, 255); SDL_RenderFillRect(renderer, &r1);
    SDL_Rect r2 = { x+7, y+7, w-14, h-14 };
    SDL_SetRenderDrawColor(renderer, fill.r, fill.g, fill.b, 255); SDL_RenderFillRect(renderer, &r2);
}

static void fillEllipse(SDL_Renderer* renderer, int cx, int cy, int rx, int ry, SDL_Color c){
    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, 255);
    for(int dy = -ry; dy <= ry; dy++){
        double t = 1.0 - (double)(dy * dy) / (double)(ry * ry);
        if(t < 0) continue;
        int dx = (int)(rx * sqrt(t));
        SDL_RenderDrawLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

static void drawBar(SDL_Renderer* renderer, int x, int y, int w, int h, float frac, SDL_Color col){
    if(frac < 0) frac = 0; if(frac > 1) frac = 1;
    SDL_SetRenderDrawColor(renderer, 56, 56, 60, 255);
    SDL_Rect bg = { x, y, w, h }; SDL_RenderFillRect(renderer, &bg);
    SDL_SetRenderDrawColor(renderer, col.r, col.g, col.b, 255);
    SDL_Rect fill = { x, y, (int)(w * frac), h }; SDL_RenderFillRect(renderer, &fill);
}

void runGameWindow(){

    SDL_Window* window = SDL_CreateWindow("Pokemon Battle Simulator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    TTF_Font* nameFont  = TTF_OpenFont(FONT_PATH, 24);
    TTF_Font* uiFont    = TTF_OpenFont(FONT_PATH, 28);
    TTF_Font* smallFont = TTF_OpenFont(FONT_PATH, 18);

    SDL_Texture* oppSprite    = loadTexture(renderer, "assets/sprites/front/charizard.png");
    SDL_Texture* playerSprite = loadTexture(renderer, "assets/sprites/back/blastoise.png");

    SDL_Color dark    = { 56, 56, 64, 255 };
    SDL_Color white   = { 250, 250, 250, 255 };
    SDL_Color cream   = { 248, 248, 216, 255 };
    SDL_Color gold    = { 210, 176, 104, 255 };
    SDL_Color outline = { 40, 40, 48, 255 };
    SDL_Color msgBlue = { 72, 96, 152, 255 };
    SDL_Color platform= { 124, 202, 100, 255 };
    SDL_Color hpGreen = { 96, 200, 96, 255 };
    SDL_Color hpYellow= { 232, 200, 64, 255 };
    SDL_Color hpRed   = { 220, 72, 72, 255 };
    SDL_Color hpLabel = { 240, 176, 40, 255 };

    float oppHp = 0.7f;     
    float playerHp = 1.0f;

    bool running = true;
    SDL_Event event;
    while(running){
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT) running = false;
        }

        //--- plain pale background with faint horizontal stripes (battle area only) ---
        SDL_SetRenderDrawColor(renderer, 234, 244, 226, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 216, 232, 210, 255);
        for(int y = 0; y < 400; y += 6) SDL_RenderDrawLine(renderer, 0, y, WINDOW_WIDTH, y);

        //--- grass platforms ---
        fillEllipse(renderer, 700, 190, 150, 30, platform);
        fillEllipse(renderer, 205, 392, 175, 34, platform);

        //--- opponent: front sprite (top-right), info box (top-left, no HP numbers) ---
        drawSprite(renderer, oppSprite, 610, 15, 180, 180);
        drawPanel3(renderer, 24, 30, 350, 80, cream, gold, outline);
        drawText(renderer, nameFont, "CHARIZARD", 42, 38, dark);
        drawText(renderer, smallFont, "Lv100", 300, 46, dark);
        drawText(renderer, smallFont, "HP", 42, 80, hpLabel);
        drawBar(renderer, 78, 82, 270, 12, oppHp, oppHp > 0.5f ? hpGreen : (oppHp > 0.2f ? hpYellow : hpRed));

        //--- player: back sprite (bottom-left), info box (bottom-right, with HP #s + EXP) ---
        drawSprite(renderer, playerSprite, 95, 205, 210, 210);
        drawPanel3(renderer, 520, 278, 360, 112, cream, gold, outline);
        drawText(renderer, nameFont, "BLASTOISE", 538, 286, dark);
        drawText(renderer, smallFont, "Lv100", 812, 294, dark);
        drawText(renderer, smallFont, "HP", 538, 328, hpLabel);
        drawBar(renderer, 574, 330, 270, 12, playerHp, playerHp > 0.5f ? hpGreen : (playerHp > 0.2f ? hpYellow : hpRed));
        drawText(renderer, smallFont, "362 / 362", 720, 350, dark);

        //--- bottom-left: message box (blue with cream border, white text) ---
        drawPanel3(renderer, 0, 400, 560, 140, msgBlue, cream, outline);
        drawText(renderer, uiFont, "What will", 34, 432, white);
        drawText(renderer, uiFont, "BLASTOISE do?", 34, 472, white);

        //--- bottom-right: options box (white, cursor before BATTLE) ---
        drawPanel3(renderer, 560, 400, 340, 140, white, white, outline);
        drawText(renderer, uiFont, "▶ BATTLE", 600, 435, dark);
        drawText(renderer, uiFont, "  SWITCH", 600, 485, dark);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    if(oppSprite)    SDL_DestroyTexture(oppSprite);
    if(playerSprite) SDL_DestroyTexture(playerSprite);
    if(smallFont) TTF_CloseFont(smallFont);
    if(uiFont)    TTF_CloseFont(uiFont);
    if(nameFont)  TTF_CloseFont(nameFont);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    TTF_Quit();
    SDL_Quit();
}

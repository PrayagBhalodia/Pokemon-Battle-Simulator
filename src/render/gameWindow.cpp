#include "gameWindow.h"
#include "../battle/battle.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <cmath>
using namespace std;

static const int WINDOW_WIDTH  = 900;
static const int WINDOW_HEIGHT = 540;
static const char* FONT_PATH = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";

//UI screens.
enum Menu { MAIN, MOVES, SWITCH_MENU, MESSAGE, OVER };

static string toLower(string s){ for(char& c : s) c = tolower((unsigned char)c); return s; }
static string toUpper(string s){ for(char& c : s) c = toupper((unsigned char)c); return s; }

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

static SDL_Color hpColor(float frac){
    if(frac > 0.5f) return { 96, 200, 96, 255 };
    if(frac > 0.2f) return { 232, 200, 64, 255 };
    return { 220, 72, 72, 255 };
}

//Move `cur` toward `target` by at most `speed`, without overshooting.
static float approach(float cur, float target, float speed){
    if(cur < target - speed) return cur + speed;
    if(cur > target + speed) return cur - speed;
    return target;
}

static void drawOption(SDL_Renderer* renderer, TTF_Font* font, const string& label,
                       int x, int y, bool selected, SDL_Color color){
    drawText(renderer, font, (selected ? "▶ " : "   ") + label, x, y, color);
}

//A small coloured tag (PAR/BRN/PSN/SLP/FRZ) for the current status; nothing if healthy.
static void drawStatusBadge(SDL_Renderer* renderer, TTF_Font* font, int x, int y, const string& status){
    if(status.empty() || status == "none") return;
    string abbr; SDL_Color col; SDL_Color txt = { 250, 250, 250, 255 };
    if(status == "paralysis"){ abbr = "PAR"; col = { 224, 192, 48, 255 }; txt = { 50, 50, 50, 255 }; }
    else if(status == "burn"){ abbr = "BRN"; col = { 232, 120, 48, 255 }; }
    else if(status == "poison"){ abbr = "PSN"; col = { 168, 72, 176, 255 }; }
    else if(status == "sleep"){ abbr = "SLP"; col = { 120, 120, 140, 255 }; }
    else if(status == "freeze"){ abbr = "FRZ"; col = { 96, 190, 230, 255 }; txt = { 40, 50, 60, 255 }; }
    else { abbr = "???"; col = { 90, 90, 100, 255 }; }

    SDL_Rect box = { x, y, 58, 24 };
    SDL_SetRenderDrawColor(renderer, 40, 40, 48, 255); SDL_RenderFillRect(renderer, &box);
    SDL_Rect inner = { x + 2, y + 2, 54, 20 };
    SDL_SetRenderDrawColor(renderer, col.r, col.g, col.b, 255); SDL_RenderFillRect(renderer, &inner);
    drawText(renderer, font, abbr, x + 12, y + 2, txt);
}

void runGameWindow(Trainer& player, Trainer& opponent){
    if(SDL_Init(SDL_INIT_VIDEO) != 0){ cout << "SDL_Init: " << SDL_GetError() << endl; return; }
    if(TTF_Init() != 0){ cout << "TTF_Init: " << TTF_GetError() << endl; SDL_Quit(); return; }
    IMG_Init(IMG_INIT_PNG);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");

    SDL_Window* window = SDL_CreateWindow("Pokemon Battle Simulator",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    TTF_Font* nameFont  = TTF_OpenFont(FONT_PATH, 24);
    TTF_Font* uiFont    = TTF_OpenFont(FONT_PATH, 26);
    TTF_Font* smallFont = TTF_OpenFont(FONT_PATH, 18);
    if(!nameFont) cout << "TTF_OpenFont: " << TTF_GetError() << endl;

    SDL_Texture* oppSprite = nullptr;
    SDL_Texture* playerSprite = nullptr;
    string loadedOpp, loadedYou;

    SDL_Color dark    = { 56, 56, 64, 255 };
    SDL_Color white   = { 250, 250, 250, 255 };
    SDL_Color cream   = { 248, 248, 216, 255 };
    SDL_Color gold    = { 210, 176, 104, 255 };
    SDL_Color outline = { 40, 40, 48, 255 };
    SDL_Color msgBlue = { 72, 96, 152, 255 };
    SDL_Color platform= { 124, 202, 100, 255 };
    SDL_Color hpLabel = { 240, 176, 40, 255 };
    SDL_Color faintCol= { 170, 90, 90, 255 };

    //The battle engine, driven by this loop.
    Battle battle(player, opponent);

    Menu menu = MAIN;
    int cursor = 0;
    vector<BattleEvent> msgQueue; //current turn's events, revealed one line at a time
    size_t msgIndex = 0;
    bool forcedSwitch = false;    //player's active fainted -> must switch

    //Animated HP values (glide toward the target each frame; snap when the Pokemon changes).
    string animOppName, animYouName;
    float animOppHp = 0, animYouHp = 0;

    //After the message queue is drained, decide the next screen.
    auto afterMessages = [&](){
        if(battle.isOver()){ menu = OVER; }
        else if(battle.needsPlayerSwitch()){ forcedSwitch = true; menu = SWITCH_MENU; cursor = 0; }
        else { forcedSwitch = false; menu = MAIN; cursor = 0; }
    };
    auto startMessages = [&](){
        msgQueue = battle.getLog();
        msgIndex = 0;
        if(msgQueue.empty()) afterMessages();
        else menu = MESSAGE;
    };

    bool running = true;
    SDL_Event event;
    while(running){
        int optionCount = (menu == MAIN)        ? 2
                        : (menu == MOVES)       ? player.getActivePokemon().getMoveCount()
                        : (menu == SWITCH_MENU) ? player.getTeamSize()
                        :                         1;

        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){ running = false; }
            else if(event.type == SDL_KEYDOWN){
                SDL_Keycode k = event.key.keysym.sym;
                bool confirm = (k == SDLK_RETURN || k == SDLK_z);
                bool back    = (k == SDLK_ESCAPE || k == SDLK_x);

                //cursor movement (only on the menus that have a cursor)
                if(menu == MAIN || menu == MOVES || menu == SWITCH_MENU){
                    if(k == SDLK_UP || k == SDLK_LEFT)   cursor = (cursor - 1 + optionCount) % optionCount;
                    if(k == SDLK_DOWN || k == SDLK_RIGHT) cursor = (cursor + 1) % optionCount;
                }

                if(menu == MAIN){
                    if(confirm) { menu = (cursor == 0) ? MOVES : SWITCH_MENU; cursor = 0; }
                }
                else if(menu == MOVES){
                    if(back) { menu = MAIN; cursor = 0; }
                    else if(confirm){ battle.takeTurnWithMove(cursor); startMessages(); }
                }
                else if(menu == SWITCH_MENU){
                    if(back && !forcedSwitch){ menu = MAIN; cursor = 0; }
                    else if(confirm){
                        bool legal = (cursor != player.getActiveIndex()) && !player.getPokemon(cursor).isFainted();
                        if(legal){
                            if(forcedSwitch) battle.forcePlayerSwitch(cursor);
                            else             battle.takeTurnWithSwitch(cursor);
                            startMessages();
                        }
                    }
                }
                else if(menu == MESSAGE){
                    if(confirm){
                        msgIndex++;
                        if(msgIndex >= msgQueue.size()) afterMessages();
                    }
                }
                //OVER: only the window-close quits.
            }
        }

        //--- live active Pokemon (used for the menus) ---
        BattlePokemon& opp = opponent.getActivePokemon();
        BattlePokemon& you = player.getActivePokemon();

        //--- what to DISPLAY: during message playback use that line's snapshot,
        //    otherwise the live state ---
        string dOppName = opp.getName(); int dOppLv = opp.getLevel(); int dOppHp = opp.getCurrentHP(); int dOppMax = opp.getMaxHP(); string dOppStatus = opp.getStatus();
        string dYouName = you.getName(); int dYouLv = you.getLevel(); int dYouHp = you.getCurrentHP(); int dYouMax = you.getMaxHP(); string dYouStatus = you.getStatus();
        if(menu == MESSAGE && msgIndex < msgQueue.size()){
            const BattleEvent& e = msgQueue[msgIndex];
            dOppName = e.oppName; dOppLv = e.oppLevel; dOppHp = e.oppHp; dOppMax = e.oppMax; dOppStatus = e.oppStatus;
            dYouName = e.youName; dYouLv = e.youLevel; dYouHp = e.youHp; dYouMax = e.youMax; dYouStatus = e.youStatus;
        }

        if(toLower(dOppName) != loadedOpp){
            if(oppSprite) SDL_DestroyTexture(oppSprite);
            oppSprite = loadTexture(renderer, "assets/sprites/front/" + toLower(dOppName) + ".png");
            loadedOpp = toLower(dOppName);
        }
        if(toLower(dYouName) != loadedYou){
            if(playerSprite) SDL_DestroyTexture(playerSprite);
            playerSprite = loadTexture(renderer, "assets/sprites/back/" + toLower(dYouName) + ".png");
            loadedYou = toLower(dYouName);
        }

        //--- animate the HP bars gliding toward the displayed target ---
        if(dOppName != animOppName){ animOppName = dOppName; animOppHp = dOppHp; }   //switch: snap
        else { float sp = dOppMax * 0.03f; if(sp < 1) sp = 1; animOppHp = approach(animOppHp, (float)dOppHp, sp); }
        if(dYouName != animYouName){ animYouName = dYouName; animYouHp = dYouHp; }
        else { float sp = dYouMax * 0.03f; if(sp < 1) sp = 1; animYouHp = approach(animYouHp, (float)dYouHp, sp); }

        float oppHp    = (dOppMax > 0) ? animOppHp / dOppMax : 0.0f;
        float playerHp = (dYouMax > 0) ? animYouHp / dYouMax : 0.0f;

        //--- background + platforms ---
        SDL_SetRenderDrawColor(renderer, 234, 244, 226, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 216, 232, 210, 255);
        for(int y = 0; y < 400; y += 6) SDL_RenderDrawLine(renderer, 0, y, WINDOW_WIDTH, y);
        fillEllipse(renderer, 700, 190, 150, 30, platform);
        fillEllipse(renderer, 205, 392, 175, 34, platform);

        //--- opponent + player boxes ---
        drawSprite(renderer, oppSprite, 610, 15, 180, 180);
        drawPanel3(renderer, 24, 30, 350, 80, cream, gold, outline);
        drawText(renderer, nameFont, toUpper(dOppName), 42, 38, dark);
        drawText(renderer, smallFont, "Lv" + to_string(dOppLv), 300, 46, dark);
        drawText(renderer, smallFont, "HP", 42, 80, hpLabel);
        drawBar(renderer, 78, 82, 270, 12, oppHp, hpColor(oppHp));
        drawStatusBadge(renderer, smallFont, 28, 116, dOppStatus);

        drawSprite(renderer, playerSprite, 95, 205, 210, 210);
        drawPanel3(renderer, 520, 278, 360, 112, cream, gold, outline);
        drawText(renderer, nameFont, toUpper(dYouName), 538, 286, dark);
        drawText(renderer, smallFont, "Lv" + to_string(dYouLv), 812, 294, dark);
        drawText(renderer, smallFont, "HP", 538, 328, hpLabel);
        drawBar(renderer, 574, 330, 270, 12, playerHp, hpColor(playerHp));
        drawText(renderer, smallFont, to_string((int)lround(animYouHp)) + " / " + to_string(dYouMax), 720, 350, dark);
        drawStatusBadge(renderer, smallFont, 524, 250, dYouStatus);

        //--- bottom-left message box ---
        drawPanel3(renderer, 0, 400, 560, 140, msgBlue, cream, outline);
        if(menu == MAIN){
            drawText(renderer, uiFont, "What will", 34, 432, white);
            drawText(renderer, uiFont, toUpper(you.getName()) + " do?", 34, 472, white);
        } else if(menu == MOVES){
            BattleMove& m = you.getMove(cursor);
            drawText(renderer, uiFont, "Choose a move:", 34, 432, white);
            drawText(renderer, smallFont, toUpper(m.getType()) + "   PP " +
                     to_string(m.getCurrentPP()) + "/" + to_string(m.getMaxPP()), 34, 478, white);
        } else if(menu == SWITCH_MENU){
            drawText(renderer, uiFont, forcedSwitch ? "Send in which" : "Switch to which", 34, 432, white);
            drawText(renderer, uiFont, "Pokemon?", 34, 472, white);
        } else if(menu == MESSAGE){
            if(msgIndex < msgQueue.size()) drawText(renderer, smallFont, msgQueue[msgIndex].message, 34, 448, white);
            drawText(renderer, smallFont, "▶ Z", 500, 505, white);
        } else { //OVER
            drawText(renderer, uiFont, battle.playerWon() ? "You won!" : "You lost...", 34, 432, white);
            drawText(renderer, smallFont, "Close the window to exit.", 34, 480, white);
        }

        //--- bottom-right options box ---
        drawPanel3(renderer, 560, 400, 340, 140, white, white, outline);
        if(menu == MAIN){
            drawOption(renderer, uiFont, "BATTLE", 590, 432, cursor == 0, dark);
            drawOption(renderer, uiFont, "SWITCH", 590, 482, cursor == 1, dark);
        }
        else if(menu == MOVES){
            for(int i = 0; i < you.getMoveCount(); i++){
                int col = i % 2, row = i / 2;
                drawOption(renderer, smallFont, you.getMove(i).getName(),
                           580 + col * 165, 420 + row * 46, cursor == i, dark);
            }
        }
        else if(menu == SWITCH_MENU){
            for(int i = 0; i < player.getTeamSize(); i++){
                BattlePokemon& p = player.getPokemon(i);
                string label = p.getName() + "  " + to_string(p.getCurrentHP()) + "/" + to_string(p.getMaxHP());
                drawOption(renderer, smallFont, label, 580, 415 + i * 30, cursor == i,
                           p.isFainted() ? faintCol : dark);
            }
        }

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

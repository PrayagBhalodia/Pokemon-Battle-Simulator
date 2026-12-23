#include "gameWindow.h"
#include "../battle/battle.h"
#include "../data/pokeDex.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <cctype>
#include <cmath>
using namespace std;

static const int WINDOW_WIDTH  = 900;
static const int WINDOW_HEIGHT = 540;
//Where DejaVuSans lives on different distros; the first one that opens is used.
static const char* FONT_PATHS[] = {
    "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",   //Debian / Ubuntu
    "/usr/share/fonts/TTF/DejaVuSans.ttf",               //Arch
};

enum Menu { MAIN, MOVES, SWITCH_MENU, MESSAGE, OVER };

static string toLower(string s){ for(char& c : s) c = tolower((unsigned char)c); return s; }
static string toUpper(string s){ for(char& c : s) c = toupper((unsigned char)c); return s; }

//Open the UI font at the given size, trying each known location.
static TTF_Font* openFont(int size){
    for(const char* path : FONT_PATHS)
        if(TTF_Font* font = TTF_OpenFont(path, size)) return font;
    cout << "Could not open DejaVuSans.ttf: " << TTF_GetError() << endl;
    return nullptr;
}

//Draw a line of text at (x, y): render the glyphs to a surface, upload to a texture, blit it.
static void drawText(SDL_Renderer* renderer, TTF_Font* font, const string& text, int x, int y, SDL_Color color){
    if(!font) return;
    SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(), color);
    if(!surface) return;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect dst = { x, y, surface->w, surface->h };
    SDL_FreeSurface(surface);
    SDL_RenderCopy(renderer, texture, nullptr, &dst);
    SDL_DestroyTexture(texture);
}

//Load a PNG file into a GPU texture (returns nullptr and logs on failure).
static SDL_Texture* loadTexture(SDL_Renderer* renderer, const string& path){
    return IMG_LoadTexture(renderer, path.c_str());
}

//Draw a GBA-style box: three nested rects (dark outer outline, mid border, inner fill).
static void drawPanel3(SDL_Renderer* renderer, int x, int y, int w, int h, SDL_Color fill, SDL_Color mid, SDL_Color outer){
    SDL_Rect r0 = { x, y, w, h };
    SDL_SetRenderDrawColor(renderer, outer.r, outer.g, outer.b, 255); SDL_RenderFillRect(renderer, &r0);
    SDL_Rect r1 = { x+3, y+3, w-6, h-6 };
    SDL_SetRenderDrawColor(renderer, mid.r, mid.g, mid.b, 255); SDL_RenderFillRect(renderer, &r1);
    SDL_Rect r2 = { x+7, y+7, w-14, h-14 };
    SDL_SetRenderDrawColor(renderer, fill.r, fill.g, fill.b, 255); SDL_RenderFillRect(renderer, &r2);
}

//Draw a filled ellipse (grass platforms, party balls) one horizontal line per row.
static void fillEllipse(SDL_Renderer* renderer, int cx, int cy, int rx, int ry, SDL_Color c){
    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, 255);
    for(int dy = -ry; dy <= ry; dy++){
        double t = 1.0 - (double)(dy * dy) / (double)(ry * ry);
        if(t < 0) continue;
        int dx = (int)(rx * sqrt(t));
        SDL_RenderDrawLine(renderer, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

//Draw an HP bar: a dark track with a colored fill whose width is `frac` (0..1) of it.
static void drawBar(SDL_Renderer* renderer, int x, int y, int w, int h, float frac, SDL_Color col){
    if(frac < 0) frac = 0; if(frac > 1) frac = 1;
    SDL_SetRenderDrawColor(renderer, 56, 56, 60, 255);
    SDL_Rect bg = { x, y, w, h }; SDL_RenderFillRect(renderer, &bg);
    SDL_SetRenderDrawColor(renderer, col.r, col.g, col.b, 255);
    SDL_Rect fill = { x, y, (int)(w * frac), h }; SDL_RenderFillRect(renderer, &fill);
}

//Pick the HP-bar colour from how full it is: green > yellow > red.
static SDL_Color hpColor(float frac){
    if(frac > 0.5f) return { 96, 200, 96, 255 };
    if(frac > 0.2f) return { 232, 200, 64, 255 };
    return { 220, 72, 72, 255 };
}

//Step `cur` toward `target` by at most `speed` (for the gliding HP bar).
static float approach(float cur, float target, float speed){
    if(cur < target - speed) return cur + speed;
    if(cur > target + speed) return cur - speed;
    return target;
}

//Map a move's type to a display colour (for coloring move names in the menu).
static SDL_Color typeColor(const string& t){
    if(t == "fire")     return { 230, 110,  60, 255 };
    if(t == "water")    return {  80, 140, 230, 255 };
    if(t == "grass")    return {  90, 175,  80, 255 };
    if(t == "electric") return { 210, 180,  40, 255 };
    if(t == "ice")      return {  90, 180, 200, 255 };
    if(t == "fighting") return { 190,  80,  70, 255 };
    if(t == "poison")   return { 150,  90, 170, 255 };
    if(t == "ground")   return { 190, 160,  90, 255 };
    if(t == "flying")   return { 120, 140, 210, 255 };
    if(t == "psychic")  return { 225, 100, 140, 255 };
    if(t == "bug")      return { 140, 170,  60, 255 };
    if(t == "rock")     return { 165, 145,  90, 255 };
    if(t == "ghost")    return { 110,  90, 160, 255 };
    if(t == "dragon")   return { 110,  90, 200, 255 };
    if(t == "dark")     return {  90,  80,  95, 255 };
    if(t == "steel")    return { 130, 130, 155, 255 };
    if(t == "fairy")    return { 215, 130, 190, 255 };
    return { 90, 90, 100, 255 };   //normal / unknown
}

//Draw one menu row, prefixed with a ▶ cursor when it is the highlighted option.
static void drawOption(SDL_Renderer* renderer, TTF_Font* font, const string& label, int x, int y, bool selected, SDL_Color color){
    drawText(renderer, font, (selected ? "▶ " : "   ") + label, x, y, color);
}
//Draw a Status Box below the GBA-style box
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

//Row of party balls: filled = alive, grey = fainted.
static void drawParty(SDL_Renderer* renderer, Trainer& t, int x, int y){
    for(int i = 0; i < t.getTeamSize(); i++){
        int cx = x + i * 26;
        fillEllipse(renderer, cx, y, 9, 9, SDL_Color{ 40, 40, 48, 255 });
        SDL_Color c = t.getPokemon(i).isFainted() ? SDL_Color{ 120, 120, 130, 255 } : SDL_Color{ 96, 200, 110, 255 };
        fillEllipse(renderer, cx, y, 7, 7, c);
    }
}

void runGame(){
    if(SDL_Init(SDL_INIT_VIDEO) != 0){ cout << "SDL_Init: " << SDL_GetError() << endl; return; }
    if(TTF_Init() != 0){ cout << "TTF_Init: " << TTF_GetError() << endl; SDL_Quit(); return; }
    IMG_Init(IMG_INIT_PNG);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");

    SDL_Window* window = SDL_CreateWindow("Pokemon Battle Simulator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    TTF_Font* nameFont  = openFont(24);
    TTF_Font* uiFont    = openFont(26);
    TTF_Font* smallFont = openFont(18);
    TTF_Font* tinyFont  = openFont(15);

    SDL_Color dark    = { 56, 56, 64, 255 };
    SDL_Color white   = { 250, 250, 250, 255 };
    SDL_Color cream   = { 248, 248, 216, 255 };
    SDL_Color gold    = { 210, 176, 104, 255 };
    SDL_Color outline = { 40, 40, 48, 255 };
    SDL_Color msgBlue = { 72, 96, 152, 255 };
    SDL_Color platform= { 124, 202, 100, 255 };
    SDL_Color hpLabel = { 240, 176, 40, 255 };
    SDL_Color faintCol= { 170, 90, 90, 255 };
    SDL_Color pickCol = { 90, 180, 100, 255 };

    vector<string> roster = getAllPokemonNames();
    bool running = true;
    SDL_Event event;

    //================= TEAM SELECTION PHASE =================
    const int COLS = 4;
    int selCursor = 0;
    vector<int> picks;
    SDL_Texture* preview = nullptr;
    string previewName;
    bool selecting = true;

    while(running && selecting){
        while(SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT){ running = false; }
            else if(event.type == SDL_KEYDOWN){
                SDL_Keycode k = event.key.keysym.sym;
                if(k == SDLK_LEFT  && selCursor % COLS > 0) selCursor--;
                if(k == SDLK_RIGHT && selCursor % COLS < COLS-1 && selCursor+1 < (int)roster.size()) selCursor++;
                if(k == SDLK_UP    && selCursor - COLS >= 0) selCursor -= COLS;
                if(k == SDLK_DOWN  && selCursor + COLS < (int)roster.size()) selCursor += COLS;
                if((k == SDLK_BACKSPACE || k == SDLK_x) && !picks.empty()) picks.pop_back();
                if(k == SDLK_RETURN || k == SDLK_z){
                    if((int)picks.size() < 3){
                        if(find(picks.begin(), picks.end(), selCursor) == picks.end())
                            picks.push_back(selCursor);
                    } 
                    else {
                        selecting = false;   
                    }
                }
            }
        }
        if(!running) break;

        if(roster[selCursor] != previewName){
            if(preview) SDL_DestroyTexture(preview);
            preview = loadTexture(renderer, "assets/sprites/front/" + roster[selCursor] + ".png");
            previewName = roster[selCursor];
        }

        SDL_SetRenderDrawColor(renderer, 234, 244, 226, 255);
        SDL_RenderClear(renderer);
        drawText(renderer, nameFont, "CHOOSE YOUR TEAM  (pick 3)", 30, 24, dark);

        //grid of names
        for(int i = 0; i < (int)roster.size(); i++){
            int col = i % COLS, row = i / COLS;
            bool picked = find(picks.begin(), picks.end(), i) != picks.end();
            drawOption(renderer, smallFont, roster[i], 30 + col * 165, 74 + row * 22, i == selCursor, picked ? pickCol : dark);
        }

        //preview sprite of the highlighted Pokemon
        SDL_Rect pv = { 680, 165, 175, 175 };
        if(preview) SDL_RenderCopy(renderer, preview, nullptr, &pv);
        drawText(renderer, nameFont, toUpper(roster[selCursor]), 700 , 330 , dark);

        //chosen team + controls
        string team = "Your team: ";
        for(int idx : picks) team += roster[idx] + "  ";
        drawText(renderer, smallFont, team, 30, 500, pickCol);
        drawText(renderer, tinyFont, "Arrows: move    Z: pick    X: remove    (pick 3, then Z to START)", 30, 522, dark);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }
    if(preview) SDL_DestroyTexture(preview);

    //================= BUILD TEAMS =================
    Trainer* playerPtr = nullptr;
    Trainer* rivalPtr = nullptr;
    if(running){
        vector<BattlePokemon> yourTeam;
        for(int idx : picks) yourTeam.push_back(getPokemon(roster[idx]));

        mt19937 rng(random_device{}());
        vector<int> pool(roster.size());
        for(size_t i = 0; i < pool.size(); i++) pool[i] = (int)i;
        shuffle(pool.begin(), pool.end(), rng);
        vector<BattlePokemon> rivalTeam;
        for(int i = 0; i < 3; i++) rivalTeam.push_back(getPokemon(roster[pool[i]]));

        playerPtr = new Trainer(yourTeam, "You");
        rivalPtr  = new Trainer(rivalTeam, "Opponent");
    }

    //================= BATTLE PHASE =================
    if(running && playerPtr && rivalPtr){
        Trainer& player = *playerPtr;
        Trainer& opponent = *rivalPtr;
        Battle battle(player, opponent);

        SDL_Texture* oppSprite = nullptr;
        SDL_Texture* playerSprite = nullptr;
        string loadedOpp, loadedYou;

        Menu menu = MAIN;
        int cursor = 0;
        vector<BattleEvent> msgQueue;
        size_t msgIndex = 0;
        bool forcedSwitch = false;
        string animOppName, animYouName;
        float animOppHp = 0, animYouHp = 0;
        long frame = 0;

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

        while(running){
            frame++;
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
                    if(menu == MAIN || menu == MOVES || menu == SWITCH_MENU){
                        if(k == SDLK_UP || k == SDLK_LEFT)   cursor = (cursor - 1 + optionCount) % optionCount;
                        if(k == SDLK_DOWN || k == SDLK_RIGHT) cursor = (cursor + 1) % optionCount;
                    }
                    if(menu == MAIN){
                        if(confirm){ menu = (cursor == 0) ? MOVES : SWITCH_MENU; cursor = 0; }
                    }
                    else if(menu == MOVES){
                        if(back){ menu = MAIN; cursor = 0; }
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
                        if(confirm){ msgIndex++; if(msgIndex >= msgQueue.size()) afterMessages(); }
                    }
                }
            }

            BattlePokemon& opp = opponent.getActivePokemon();
            BattlePokemon& you = player.getActivePokemon();

            //display values: snapshot during message playback, else live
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

            //animate HP toward target (snap if the Pokemon changed)
            if(dOppName != animOppName){ animOppName = dOppName; animOppHp = dOppHp; }
            else { float sp = dOppMax * 0.03f; if(sp < 1) sp = 1; animOppHp = approach(animOppHp, (float)dOppHp, sp); }
            if(dYouName != animYouName){ animYouName = dYouName; animYouHp = dYouHp; }
            else { float sp = dYouMax * 0.03f; if(sp < 1) sp = 1; animYouHp = approach(animYouHp, (float)dYouHp, sp); }
            float oppHp    = (dOppMax > 0) ? animOppHp / dOppMax : 0.0f;
            float playerHp = (dYouMax > 0) ? animYouHp / dYouMax : 0.0f;

            //hit-shake while a bar is still draining; faint drop+fade at 0 HP
            int oppShake = (animOppHp > dOppHp + 0.5f) ? (((frame / 2) % 2) ? 6 : -6) : 0;
            int youShake = (animYouHp > dYouHp + 0.5f) ? (((frame / 2) % 2) ? 6 : -6) : 0;
            int oppDrop  = (dOppHp <= 0) ? 46 : 0;   Uint8 oppAlpha = (dOppHp <= 0) ? 110 : 255;
            int youDrop  = (dYouHp <= 0) ? 46 : 0;   Uint8 youAlpha = (dYouHp <= 0) ? 110 : 255;

            //--- background + platforms ---
            SDL_SetRenderDrawColor(renderer, 234, 244, 226, 255);
            SDL_RenderClear(renderer);
            SDL_SetRenderDrawColor(renderer, 216, 232, 210, 255);
            for(int y = 0; y < 400; y += 6) SDL_RenderDrawLine(renderer, 0, y, WINDOW_WIDTH, y);
            fillEllipse(renderer, 700, 190, 150, 30, platform);
            fillEllipse(renderer, 205, 392, 175, 34, platform);

            //--- opponent sprite (with shake/faint) + info box ---
            if(oppSprite){
                SDL_SetTextureAlphaMod(oppSprite, oppAlpha);
                SDL_Rect d = { 610 + oppShake, 15 + oppDrop, 180, 180 };
                SDL_RenderCopy(renderer, oppSprite, nullptr, &d);
                SDL_SetTextureAlphaMod(oppSprite, 255);
            }
            drawPanel3(renderer, 24, 30, 350, 80, cream, gold, outline);
            drawText(renderer, nameFont, toUpper(dOppName), 42, 38, dark);
            drawText(renderer, smallFont, "Lv" + to_string(dOppLv), 300, 46, dark);
            drawText(renderer, smallFont, "HP", 42, 80, hpLabel);
            drawBar(renderer, 78, 82, 270, 12, oppHp, hpColor(oppHp));
            drawStatusBadge(renderer, smallFont, 28, 116, dOppStatus);
            drawParty(renderer, opponent, 214, 124);

            //--- player sprite (with shake/faint) + info box ---
            if(playerSprite){
                SDL_SetTextureAlphaMod(playerSprite, youAlpha);
                SDL_Rect d = { 95 + youShake, 205 + youDrop, 210, 210 };
                SDL_RenderCopy(renderer, playerSprite, nullptr, &d);
                SDL_SetTextureAlphaMod(playerSprite, 255);
            }
            drawPanel3(renderer, 520, 278, 360, 112, cream, gold, outline);
            drawText(renderer, nameFont, toUpper(dYouName), 538, 286, dark);
            drawText(renderer, smallFont, "Lv" + to_string(dYouLv), 812, 294, dark);
            drawText(renderer, smallFont, "HP", 538, 328, hpLabel);
            drawBar(renderer, 574, 330, 270, 12, playerHp, hpColor(playerHp));
            drawText(renderer, smallFont, to_string((int)lround(animYouHp)) + " / " + to_string(dYouMax), 720, 350, dark);
            drawStatusBadge(renderer, smallFont, 524, 250, dYouStatus);
            drawParty(renderer, player, 710, 256);

            //--- bottom-left message box ---
            drawPanel3(renderer, 0, 400, 560, 140, msgBlue, cream, outline);
            if(menu == MAIN){
                drawText(renderer, uiFont, "What will", 34, 432, white);
                drawText(renderer, uiFont, toUpper(you.getName()) + " do?", 34, 472, white);
            } else if(menu == MOVES){
                BattleMove& m = you.getMove(cursor);
                string pw = m.getAttackPower() > 0 ? to_string(m.getAttackPower()) : "--";
                drawText(renderer, uiFont, "Choose a move:", 34, 428, white);
                drawText(renderer, smallFont, toUpper(m.getType()) + "   PWR " + pw +
                         "   PP " + to_string(m.getCurrentPP()) + "/" + to_string(m.getMaxPP()), 34, 478, white);
            } else if(menu == SWITCH_MENU){
                drawText(renderer, uiFont, forcedSwitch ? "Send in which" : "Switch to which", 34, 432, white);
                drawText(renderer, uiFont, "Pokemon?", 34, 472, white);
            } else if(menu == MESSAGE){
                if(msgIndex < msgQueue.size()) drawText(renderer, smallFont, msgQueue[msgIndex].message, 34, 448, white);
                drawText(renderer, smallFont, "▶ Z", 500, 505, white);
            } else {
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
                               580 + col * 165, 420 + row * 46, cursor == i, typeColor(you.getMove(i).getType()));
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
    }

    delete playerPtr;
    delete rivalPtr;
    if(tinyFont)  TTF_CloseFont(tinyFont);
    if(smallFont) TTF_CloseFont(smallFont);
    if(uiFont)    TTF_CloseFont(uiFont);
    if(nameFont)  TTF_CloseFont(nameFont);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    TTF_Quit();
    SDL_Quit();
}

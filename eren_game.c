#include <SDL.h>
#include <SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define WINDOW_WIDTH 1000
#define WINDOW_HEIGHT 700
#define MAX_WORD_LENGTH 10
#define LETTER_CHANGE_TIME 700  // 0.7 saniyede bir harf değişir - çok hızlı!
#define GAME_DURATION 60000  // 1 dakika = 60000 milisaniye
#define HIGH_SCORE_FILE "eren_game_highscore.txt"

// Kelime havuzu
const char* WORD_POOL[] = {
    "EREN", "ALI", "AYSE", "MEHMET", "FATMA",
    "AHMET", "ZEYNEP", "EMRE", "DENIZ", "CAN",
    "EDA", "SELIN", "BARIS", "ELIF", "KEMAL",
    "ASLI", "BURAK", "CEREN", "MURAT", "GIZEM",
    "SERKAN", "EBRU", "ONUR", "NALAN", "ARDA",
    "PELIN", "TUNA", "MELISA", "KAAN", "IREM",
    "OZAN", "DEFNE", "SINAN", "ESRA", "TOLGA",
    "NISA", "BERK", "AHU", "ENES", "DURU",
    "KAYA", "LALE", "MERT", "NIDA", "ORHAN",
    "PEMBE", "RAMAZAN", "SEDA", "TARIK", "UMUT",
    "VELI", "YALCIN", "ZEKI", "BORA", "CANER",
    "DOGAN", "EMINE", "FIKRET", "GULCE", "HAKAN"
};
const int WORD_POOL_SIZE = sizeof(WORD_POOL) / sizeof(WORD_POOL[0]);

typedef struct {
    int score;
    int total_clicks;
    int correct_clicks;
    int wrong_clicks;
} GameStats;

typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font_large;
    TTF_Font* font_medium;
    TTF_Font* font_small;
    int running;
    char current_letter;
    Uint32 last_letter_change;
    GameStats stats;
    int show_feedback;
    Uint32 feedback_start;
    int last_correct;
    int letter_answered;
    Uint32 game_start_time;
    int high_score;
    int game_started;
    char target_word[MAX_WORD_LENGTH];
} Game;

int isInName(char c, const char* word) {
    c = toupper(c);
    for (int i = 0; i < strlen(word); i++) {
        if (word[i] == c) {
            return 1;
        }
    }
    return 0;
}

char getRandomLetter() {
    return 'A' + (rand() % 26);
}

const char* getRandomWord() {
    int index = rand() % WORD_POOL_SIZE;
    return WORD_POOL[index];
}

int loadHighScore() {
    FILE* file = fopen(HIGH_SCORE_FILE, "r");
    if (file == NULL) {
        return 0;
    }
    int score = 0;
    fscanf(file, "%d", &score);
    fclose(file);
    return score;
}

void saveHighScore(int score) {
    FILE* file = fopen(HIGH_SCORE_FILE, "w");
    if (file != NULL) {
        fprintf(file, "%d", score);
        fclose(file);
    }
}

void formatTime(int milliseconds, char* buffer) {
    int seconds = milliseconds / 1000;
    int minutes = seconds / 60;
    seconds = seconds % 60;
    sprintf(buffer, "%d:%02d", minutes, seconds);
}

void drawText(SDL_Renderer* renderer, TTF_Font* font, const char* text, int x, int y, SDL_Color color) {
    SDL_Surface* surface = TTF_RenderText_Blended(font, text, color);
    if (!surface) return;
    
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect rect = {x, y, surface->w, surface->h};
    
    SDL_RenderCopy(renderer, texture, NULL, &rect);
    
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void drawCenteredText(SDL_Renderer* renderer, TTF_Font* font, const char* text, int y, SDL_Color color) {
    SDL_Surface* surface = TTF_RenderText_Blended(font, text, color);
    if (!surface) return;
    
    int x = (WINDOW_WIDTH - surface->w) / 2;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect rect = {x, y, surface->w, surface->h};
    
    SDL_RenderCopy(renderer, texture, NULL, &rect);
    
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void drawBox(SDL_Renderer* renderer, int x, int y, int w, int h, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderDrawRect(renderer, &rect);
    SDL_RenderDrawRect(renderer, &(SDL_Rect){x+1, y+1, w-2, h-2});
    SDL_RenderDrawRect(renderer, &(SDL_Rect){x+2, y+2, w-4, h-4});
}

void drawFilledRoundedRect(SDL_Renderer* renderer, int x, int y, int w, int h, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderFillRect(renderer, &rect);
}

void drawRoundedRect(SDL_Renderer* renderer, int x, int y, int w, int h, int radius, SDL_Color color) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    
    // Ana dikdörtgen
    SDL_Rect center = {x + radius, y + radius, w - 2*radius, h - 2*radius};
    SDL_RenderFillRect(renderer, &center);
    
    // Kenarlar
    SDL_Rect top = {x + radius, y, w - 2*radius, radius};
    SDL_Rect bottom = {x + radius, y + h - radius, w - 2*radius, radius};
    SDL_Rect left = {x, y + radius, radius, h - 2*radius};
    SDL_Rect right = {x + w - radius, y + radius, radius, h - 2*radius};
    
    SDL_RenderFillRect(renderer, &top);
    SDL_RenderFillRect(renderer, &bottom);
    SDL_RenderFillRect(renderer, &left);
    SDL_RenderFillRect(renderer, &right);
    
    // Köşeler - basit yaklaşım
    for (int i = 0; i < radius; i++) {
        int offset = radius - i;
        SDL_Rect corner_tl = {x + i, y + offset - 1, 1, 1};
        SDL_Rect corner_tr = {x + w - i - 1, y + offset - 1, 1, 1};
        SDL_Rect corner_bl = {x + i, y + h - offset, 1, 1};
        SDL_Rect corner_br = {x + w - i - 1, y + h - offset, 1, 1};
        
        SDL_RenderFillRect(renderer, &corner_tl);
        SDL_RenderFillRect(renderer, &corner_tr);
        SDL_RenderFillRect(renderer, &corner_bl);
        SDL_RenderFillRect(renderer, &corner_br);
    }
}

void drawGlassmorphicCard(SDL_Renderer* renderer, int x, int y, int w, int h, SDL_Color base_color) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    
    // Arka plan blur simülasyonu için hafif transparan katman
    SDL_Color bg = {base_color.r, base_color.g, base_color.b, 180};
    drawRoundedRect(renderer, x, y, w, h, 20, bg);
    
    // Üst aydınlatma efekti (glass reflection)
    SDL_Color highlight = {255, 255, 255, 20};
    drawRoundedRect(renderer, x, y, w, h/3, 20, highlight);
    
    // İnce border
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 40);
    for (int i = 0; i < 2; i++) {
        SDL_Rect border = {x + i, y + i, w - 2*i, h - 2*i};
        SDL_RenderDrawRect(renderer, &border);
    }
}

void drawGlow(SDL_Renderer* renderer, int x, int y, int w, int h, SDL_Color color, int glow_size) {
    for (int i = glow_size; i > 0; i--) {
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        int alpha = (255 * i) / (glow_size * 3);
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, alpha);
        drawRoundedRect(renderer, x - i, y - i, w + i*2, h + i*2, 20, 
                       (SDL_Color){color.r, color.g, color.b, alpha});
    }
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}

void drawStartScreen(Game* game) {
    // iOS 18 tarzı gradient arka plan - daha yumuşak
    for (int y = 0; y < WINDOW_HEIGHT; y++) {
        float gradient = (float)y / WINDOW_HEIGHT;
        int r = 10 + (int)(gradient * 15);
        int g = 10 + (int)(gradient * 20);
        int b = 30 + (int)(gradient * 30);
        SDL_SetRenderDrawColor(game->renderer, r, g, b, 255);
        SDL_RenderDrawLine(game->renderer, 0, y, WINDOW_WIDTH, y);
    }
    
    SDL_Color white = {255, 255, 255, 255};
    SDL_Color cyan = {100, 240, 255, 255};
    SDL_Color yellow = {255, 220, 120, 255};
    SDL_Color green = {120, 255, 150, 255};
    SDL_Color purple = {160, 120, 255, 255};
    SDL_Color glow_purple = {160, 120, 255, 80};
    SDL_Color card_dark = {20, 25, 40, 200};
    
    SDL_SetRenderDrawBlendMode(game->renderer, SDL_BLENDMODE_BLEND);
    
    // Ana başlık - glassmorphic card (Oyun adı: EREN)
    drawGlow(game->renderer, 150, 60, 700, 120, glow_purple, 25);
    drawGlassmorphicCard(game->renderer, 150, 60, 700, 120, card_dark);
    drawCenteredText(game->renderer, game->font_large, "EREN", 95, purple);
    
    // Hedef kelime kartı
    drawGlassmorphicCard(game->renderer, 200, 210, 600, 90, card_dark);
    char target_text[100];
    sprintf(target_text, "HEDEF KELIME: %s", game->target_word);
    drawCenteredText(game->renderer, game->font_medium, target_text, 245, yellow);
    
    // Kurallar kartı - glassmorphic
    drawGlassmorphicCard(game->renderer, 225, 330, 550, 140, card_dark);
    
    drawCenteredText(game->renderer, game->font_small, "KONTROLLER", 350, cyan);
    char rule_text[100];
    sprintf(rule_text, "E   =   Harf %s'de VAR", game->target_word);
    drawCenteredText(game->renderer, game->font_small, rule_text, 385, green);
    sprintf(rule_text, "N   =   Harf %s'de YOK", game->target_word);
    drawCenteredText(game->renderer, game->font_small, rule_text, 415, cyan);
    
    // Rekor kartı - küçük glassmorphic
    drawGlassmorphicCard(game->renderer, 325, 495, 350, 65, card_dark);
    char score_text[100];
    sprintf(score_text, "EN YUKSEK: %d", game->high_score);
    drawCenteredText(game->renderer, game->font_small, score_text, 520, yellow);
    
    // iOS tarzı modern buton - gradient ve glow
    SDL_Color button_green = {80, 220, 120, 255};
    drawGlow(game->renderer, 300, 585, 400, 70, (SDL_Color){80, 220, 120, 100}, 20);
    
    // Buton gradient efekti
    for (int i = 0; i < 70; i++) {
        float gradient = (float)i / 70;
        int g_val = 220 - (int)(gradient * 30);
        SDL_SetRenderDrawColor(game->renderer, 80, g_val, 120, 255);
        SDL_Rect line = {300, 585 + i, 400, 1};
        SDL_RenderFillRect(game->renderer, &line);
    }
    drawRoundedRect(game->renderer, 300, 585, 400, 70, 35, button_green);
    
    drawCenteredText(game->renderer, game->font_large, "SPACE", 610, white);
    
    SDL_SetRenderDrawBlendMode(game->renderer, SDL_BLENDMODE_NONE);
    SDL_RenderPresent(game->renderer);
}

void render(Game* game) {
    // Eğer oyun başlamadıysa başlangıç ekranını göster
    if (!game->game_started) {
        drawStartScreen(game);
        return;
    }
    
    // iOS 18 tarzı gradient arka plan
    for (int y = 0; y < WINDOW_HEIGHT; y++) {
        float gradient = (float)y / WINDOW_HEIGHT;
        int r = 8 + (int)(gradient * 18);
        int g = 8 + (int)(gradient * 25);
        int b = 28 + (int)(gradient * 35);
        SDL_SetRenderDrawColor(game->renderer, r, g, b, 255);
        SDL_RenderDrawLine(game->renderer, 0, y, WINDOW_WIDTH, y);
    }
    
    SDL_Color white = {255, 255, 255, 255};
    SDL_Color green = {120, 255, 150, 255};
    SDL_Color red = {255, 120, 120, 255};
    SDL_Color yellow = {255, 230, 120, 255};
    SDL_Color cyan = {130, 230, 255, 255};
    SDL_Color purple = {200, 160, 255, 255};
    SDL_Color orange = {255, 190, 100, 255};
    SDL_Color card_dark = {18, 22, 35, 220};
    SDL_Color glow_color = {150, 180, 255, 60};
    
    SDL_SetRenderDrawBlendMode(game->renderer, SDL_BLENDMODE_BLEND);
    
    // Üst bar - glassmorphic
    drawGlassmorphicCard(game->renderer, 30, 20, 940, 75, card_dark);
    drawText(game->renderer, game->font_medium, "HARF OYUNU", 60, 38, cyan);
    
    // Hedef kelime
    char target_display[100];
    sprintf(target_display, "HEDEF: %s", game->target_word);
    drawText(game->renderer, game->font_medium, target_display, 380, 38, yellow);
    
    // Süre - büyük ve modern
    Uint32 current_time = SDL_GetTicks();
    int elapsed = current_time - game->game_start_time;
    int remaining = GAME_DURATION - elapsed;
    if (remaining < 0) remaining = 0;
    
    char time_text[50];
    formatTime(remaining, time_text);
    
    SDL_Color time_color = cyan;
    if (remaining < 20000) {
        time_color = red;
    } else if (remaining < 40000) {
        time_color = orange;
    }
    
    drawText(game->renderer, game->font_large, time_text, 770, 30, time_color);
    
    // Merkez - Ana harf kartı (glassmorphic, büyük glow)
    drawGlow(game->renderer, 330, 135, 340, 340, glow_color, 30);
    drawGlassmorphicCard(game->renderer, 330, 135, 340, 340, card_dark);
    
    char letter_str[2] = {game->current_letter, '\0'};
    drawCenteredText(game->renderer, game->font_large, letter_str, 255, white);
    
    // Sol panel - İstatistikler (glassmorphic)
    drawGlassmorphicCard(game->renderer, 30, 135, 270, 340, card_dark);
    
    char score_text[100];
    drawText(game->renderer, game->font_small, "SKOR", 120, 155, cyan);
    sprintf(score_text, "%d", game->stats.score);
    drawText(game->renderer, game->font_large, score_text, 90, 180, yellow);
    
    // Seperatör çizgisi
    SDL_SetRenderDrawColor(game->renderer, 255, 255, 255, 30);
    SDL_RenderDrawLine(game->renderer, 50, 250, 280, 250);
    
    drawText(game->renderer, game->font_small, "REKOR", 115, 270, purple);
    sprintf(score_text, "%d", game->high_score);
    drawText(game->renderer, game->font_small, score_text, 125, 300, white);
    
    SDL_RenderDrawLine(game->renderer, 50, 340, 280, 340);
    
    drawText(game->renderer, game->font_small, "DOGRU", 115, 360, green);
    sprintf(score_text, "%d", game->stats.correct_clicks);
    drawText(game->renderer, game->font_small, score_text, 140, 390, green);
    
    drawText(game->renderer, game->font_small, "YANLIS", 110, 420, red);
    sprintf(score_text, "%d", game->stats.wrong_clicks);
    drawText(game->renderer, game->font_small, score_text, 140, 450, red);
    
    // Sağ panel - Kontroller (glassmorphic)
    drawGlassmorphicCard(game->renderer, 700, 135, 270, 340, card_dark);
    
    drawText(game->renderer, game->font_small, "KONTROLLER", 750, 155, cyan);
    
    SDL_RenderDrawLine(game->renderer, 720, 190, 950, 190);
    
    // E tuşu - mini glassmorphic buton
    drawGlassmorphicCard(game->renderer, 740, 220, 200, 50, (SDL_Color){20, 120, 80, 200});
    drawText(game->renderer, game->font_medium, "E", 780, 230, white);
    drawText(game->renderer, game->font_small, "= VAR", 815, 235, green);
    
    // N tuşu - mini glassmorphic buton
    drawGlassmorphicCard(game->renderer, 740, 290, 200, 50, (SDL_Color){120, 40, 60, 200});
    drawText(game->renderer, game->font_medium, "N", 780, 300, white);
    drawText(game->renderer, game->font_small, "= YOK", 815, 305, red);
    
    SDL_RenderDrawLine(game->renderer, 720, 360, 950, 360);
    
    drawText(game->renderer, game->font_small, "ESC = CIKIS", 770, 395, purple);
    
    // Feedback - floating glassmorphic card
    if (game->show_feedback) {
        drawGlow(game->renderer, 325, 500, 350, 85, 
                (game->last_correct ? (SDL_Color){120, 255, 150, 100} : (SDL_Color){255, 120, 120, 100}), 15);
        drawGlassmorphicCard(game->renderer, 325, 500, 350, 85, card_dark);
        
        if (game->last_correct) {
            drawCenteredText(game->renderer, game->font_medium, "DOGRU! +10", 532, green);
        } else {
            if (game->letter_answered) {
                drawCenteredText(game->renderer, game->font_medium, "YANLIS! -5", 532, red);
            } else {
                drawCenteredText(game->renderer, game->font_medium, "SURE DOLDU! -5", 532, red);
            }
        }
    }
    
    SDL_SetRenderDrawBlendMode(game->renderer, SDL_BLENDMODE_NONE);
    SDL_RenderPresent(game->renderer);
}

void handleInput(Game* game, SDL_Event* event) {
    if (event->type == SDL_QUIT) {
        game->running = 0;
    } else if (event->type == SDL_KEYDOWN) {
        if (event->key.keysym.sym == SDLK_ESCAPE) {
            game->running = 0;
        }
        
        // Oyun başlamadıysa sadece SPACE'i dinle
        if (!game->game_started) {
            if (event->key.keysym.sym == SDLK_SPACE) {
                game->game_started = 1;
                game->game_start_time = SDL_GetTicks();
                game->last_letter_change = SDL_GetTicks();
            }
            return;
        }
        
        // Oyun başladıysa E ve N tuşlarını dinle
        char key = toupper(event->key.keysym.sym);
        if (key == 'E' || key == 'N') {
            int is_in_name = isInName(game->current_letter, game->target_word);
            int user_says_yes = (key == 'E');
            
            game->stats.total_clicks++;
            
            if ((user_says_yes && is_in_name) || (!user_says_yes && !is_in_name)) {
                game->stats.score += 10;
                game->stats.correct_clicks++;
                game->last_correct = 1;
            } else {
                game->stats.score -= 5;
                game->stats.wrong_clicks++;
                game->last_correct = 0;
            }
            
            // Feedback göster
            game->show_feedback = 1;
            game->feedback_start = SDL_GetTicks();
            
            // Harfe cevap verildi olarak işaretle
            game->letter_answered = 1;
            
            // Hemen yeni harf
            game->current_letter = getRandomLetter();
            game->last_letter_change = SDL_GetTicks();
        }
    }
}

void update(Game* game) {
    // Oyun başlamadıysa güncelleme yapma
    if (!game->game_started) {
        return;
    }
    
    Uint32 current_time = SDL_GetTicks();
    
    // Oyun süresini kontrol et
    int elapsed = current_time - game->game_start_time;
    if (elapsed >= GAME_DURATION) {
        game->running = 0;
        return;
    }
    
    // Otomatik harf değiştir - eğer cevaplanmadıysa puan kaybı
    if (current_time - game->last_letter_change > LETTER_CHANGE_TIME) {
        // Eğer bu harfe cevap verilmediyse puan kaybı
        if (!game->letter_answered) {
            game->stats.score -= 5;
            game->stats.wrong_clicks++;
            game->last_correct = 0;
            game->show_feedback = 1;
            game->feedback_start = current_time;
        }
        
        game->current_letter = getRandomLetter();
        game->last_letter_change = current_time;
        game->letter_answered = 0;  // Yeni harf için sıfırla
    }
    
    // Feedback'i gizle
    if (game->show_feedback && current_time - game->feedback_start > 500) {
        game->show_feedback = 0;
    }
}

int initGame(Game* game) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL baslatilamadi: %s\n", SDL_GetError());
        return 0;
    }
    
    if (TTF_Init() < 0) {
        printf("SDL_ttf baslatilamadi: %s\n", TTF_GetError());
        return 0;
    }
    
    game->window = SDL_CreateWindow(
        "Harf Oyunu - Modern Edition",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    
    if (!game->window) {
        printf("Pencere olusturulamadi: %s\n", SDL_GetError());
        return 0;
    }
    
    game->renderer = SDL_CreateRenderer(game->window, -1, SDL_RENDERER_ACCELERATED);
    if (!game->renderer) {
        printf("Renderer olusturulamadi: %s\n", SDL_GetError());
        return 0;
    }
    
    // Sistem fontunu kullan
    game->font_large = TTF_OpenFont("/System/Library/Fonts/Helvetica.ttc", 128);
    game->font_medium = TTF_OpenFont("/System/Library/Fonts/Helvetica.ttc", 36);
    game->font_small = TTF_OpenFont("/System/Library/Fonts/Helvetica.ttc", 20);
    
    if (!game->font_large || !game->font_medium || !game->font_small) {
        printf("Font yuklenemedi: %s\n", TTF_GetError());
        return 0;
    }
    
    game->running = 1;
    game->current_letter = getRandomLetter();
    game->last_letter_change = SDL_GetTicks();
    game->game_start_time = SDL_GetTicks();
    game->stats.score = 0;
    game->stats.total_clicks = 0;
    game->stats.correct_clicks = 0;
    game->stats.wrong_clicks = 0;
    game->show_feedback = 0;
    game->letter_answered = 0;
    game->high_score = loadHighScore();
    game->game_started = 0;  // Oyun başlangıçta bekleme modunda
    
    // Rastgele kelime seç
    strcpy(game->target_word, getRandomWord());
    
    return 1;
}

void showFinalScreen(Game* game) {
    SDL_Event event;
    int waiting = 1;
    
    // Yeni rekor kontrolü
    int is_new_record = 0;
    if (game->stats.score > game->high_score) {
        game->high_score = game->stats.score;
        saveHighScore(game->high_score);
        is_new_record = 1;
    }
    
    while (waiting) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT || 
                (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) {
                waiting = 0;
            }
        }
        
        // Ultra soft gradient background (iOS 18 style)
        for (int y = 0; y < WINDOW_HEIGHT; y++) {
            float gradient = (float)y / WINDOW_HEIGHT;
            int r = 8 + (int)(gradient * 20);
            int g = 10 + (int)(gradient * 18);
            int b = 22 + (int)(gradient * 25);
            SDL_SetRenderDrawColor(game->renderer, r, g, b, 255);
            SDL_RenderDrawLine(game->renderer, 0, y, WINDOW_WIDTH, y);
        }
        
        SDL_Color white = {240, 245, 250, 255};
        SDL_Color cyan = {100, 220, 255, 255};
        SDL_Color yellow = {255, 220, 80, 255};
        SDL_Color green = {80, 240, 140, 255};
        SDL_Color gold = {255, 200, 60, 255};
        SDL_Color purple = {180, 140, 255, 255};
        SDL_Color card_dark = {18, 22, 35, 220};
        SDL_Color card_lighter = {25, 30, 45, 200};
        
        SDL_SetRenderDrawBlendMode(game->renderer, SDL_BLENDMODE_BLEND);
        
        // Başlık kartı - büyük glassmorphic card
        SDL_Color title_glow = {100, 220, 255, 80};
        drawGlow(game->renderer, 200, 50, 600, 110, title_glow, 35);
        drawGlassmorphicCard(game->renderer, 200, 50, 600, 110, card_dark);
        drawCenteredText(game->renderer, game->font_large, "OYUN BITTI!", 85, cyan);
        
        // Ana skor kartı - ultra modern glassmorphic
        SDL_Color score_glow = {255, 220, 80, 100};
        drawGlow(game->renderer, 230, 190, 540, 140, score_glow, 40);
        drawGlassmorphicCard(game->renderer, 230, 190, 540, 140, card_dark);
        
        char text[100];
        drawText(game->renderer, game->font_small, "SKORUN", 460, 210, white);
        
        // Glow around score number
        SDL_Color num_glow = {255, 220, 80, 60};
        drawGlow(game->renderer, 350, 235, 300, 80, num_glow, 25);
        
        sprintf(text, "%d", game->stats.score);
        drawCenteredText(game->renderer, game->font_large, text, 255, yellow);
        
        // Yeni rekor kartı - altın glow ile
        if (is_new_record) {
            SDL_Color record_glow = {255, 200, 60, 120};
            drawGlow(game->renderer, 280, 360, 440, 70, record_glow, 30);
            drawGlassmorphicCard(game->renderer, 280, 360, 440, 70, card_dark);
            
            // Animasyonlu yıldız efekti için ekstra highlight
            SDL_Color star_glow = {255, 240, 100, 50};
            drawGlow(game->renderer, 300, 370, 400, 50, star_glow, 20);
            
            drawCenteredText(game->renderer, game->font_medium, "⭐ YENI REKOR! ⭐", 383, gold);
        }
        
        // İstatistikler kartı - modern grid layout
        int stats_y = is_new_record ? 460 : 360;
        drawGlassmorphicCard(game->renderer, 230, stats_y, 540, 180, card_dark);
        
        // High score bölümü
        drawText(game->renderer, game->font_small, "En Yuksek Skor", 410, stats_y + 20, purple);
        sprintf(text, "%d", game->high_score);
        drawText(game->renderer, game->font_large, text, 440, stats_y + 45, gold);
        
        // Separator line
        SDL_SetRenderDrawColor(game->renderer, 255, 255, 255, 30);
        SDL_RenderDrawLine(game->renderer, 260, stats_y + 115, 740, stats_y + 115);
        
        // Doğruluk istatistikleri
        sprintf(text, "Dogru: %d  •  Yanlis: %d", game->stats.correct_clicks, game->stats.wrong_clicks);
        drawCenteredText(game->renderer, game->font_small, text, stats_y + 130, white);
        
        if (game->stats.total_clicks > 0) {
            float accuracy = (float)game->stats.correct_clicks / game->stats.total_clicks * 100;
            sprintf(text, "Dogruluk Orani: %.1f%%", accuracy);
            
            // Doğruluk rengi (yeşil için yüksek, sarı için orta, kırmızı için düşük)
            SDL_Color accuracy_color;
            if (accuracy >= 80) {
                accuracy_color = green;
            } else if (accuracy >= 60) {
                accuracy_color = yellow;
            } else {
                accuracy_color = (SDL_Color){255, 100, 100, 255};
            }
            
            drawCenteredText(game->renderer, game->font_small, text, stats_y + 155, accuracy_color);
        }
        
        // Performans değerlendirmesi kartı - mini glassmorphic badge
        int badge_y = is_new_record ? 670 : 570;
        SDL_Color badge_glow;
        SDL_Color badge_color;
        const char* badge_text;
        
        if (game->stats.score >= 200) {
            badge_text = "🏆 EFSANE!";
            badge_color = gold;
            badge_glow = (SDL_Color){255, 200, 60, 100};
        } else if (game->stats.score >= 150) {
            badge_text = "⚡ MUKEMMEL!";
            badge_color = yellow;
            badge_glow = (SDL_Color){255, 220, 80, 90};
        } else if (game->stats.score >= 100) {
            badge_text = "✨ HARIKA!";
            badge_color = green;
            badge_glow = (SDL_Color){80, 240, 140, 80};
        } else if (game->stats.score >= 50) {
            badge_text = "💫 GUZEL!";
            badge_color = cyan;
            badge_glow = (SDL_Color){100, 220, 255, 70};
        } else {
            badge_text = "Tekrar dene!";
            badge_color = purple;
            badge_glow = (SDL_Color){180, 140, 255, 60};
        }
        
        drawGlow(game->renderer, 300, badge_y, 400, 60, badge_glow, 25);
        drawGlassmorphicCard(game->renderer, 300, badge_y, 400, 60, card_dark);
        drawCenteredText(game->renderer, game->font_medium, badge_text, badge_y + 23, badge_color);
        
        // Çıkış talimatı - minimal ve şık
        drawText(game->renderer, game->font_small, "ESC ile cikis", 440, 665, (SDL_Color){180, 180, 200, 180});
        
        SDL_SetRenderDrawBlendMode(game->renderer, SDL_BLENDMODE_NONE);
        SDL_RenderPresent(game->renderer);
        SDL_Delay(16);
    }
}

void cleanup(Game* game) {
    if (game->font_large) TTF_CloseFont(game->font_large);
    if (game->font_medium) TTF_CloseFont(game->font_medium);
    if (game->font_small) TTF_CloseFont(game->font_small);
    if (game->renderer) SDL_DestroyRenderer(game->renderer);
    if (game->window) SDL_DestroyWindow(game->window);
    TTF_Quit();
    SDL_Quit();
}

int main(int argc, char* argv[]) {
    srand(time(NULL));
    
    Game game;
    if (!initGame(&game)) {
        printf("Oyun baslatilamadi!\n");
        return 1;
    }
    
    SDL_Event event;
    while (game.running) {
        while (SDL_PollEvent(&event)) {
            handleInput(&game, &event);
        }
        
        update(&game);
        render(&game);
        
        SDL_Delay(16);  // ~60 FPS
    }
    
    showFinalScreen(&game);
    cleanup(&game);
    
    return 0;
}

#include <stdint.h>
#include "words.h"

#define SCREEN_W 240
#define SCREEN_H 160

#define REG_DISPCNT  (*(volatile uint16_t *)0x04000000)
#define REG_VCOUNT   (*(volatile uint16_t *)0x04000006)
#define REG_KEYINPUT (*(volatile uint16_t *)0x04000130)
#define VRAM         ((volatile uint16_t *)0x06000000)

#define MODE_3     0x0003
#define BG2_ENABLE 0x0400

#define KEY_A      (1u << 0)
#define KEY_B      (1u << 1)
#define KEY_SELECT (1u << 2)
#define KEY_START  (1u << 3)
#define KEY_RIGHT  (1u << 4)
#define KEY_LEFT   (1u << 5)
#define KEY_UP     (1u << 6)
#define KEY_DOWN   (1u << 7)

#define RGB15(r, g, b) ((uint16_t)(((b) << 10) | ((g) << 5) | (r)))

#define COL_BG        RGB15(2, 2, 3)
#define COL_TILE      RGB15(4, 4, 6)
#define COL_BORDER    RGB15(11, 12, 15)
#define COL_CURSOR    RGB15(31, 31, 31)
#define COL_ACCENT    RGB15(12, 24, 31)
#define COL_TEXT      RGB15(31, 31, 31)
#define COL_DARK_TEXT RGB15(2, 2, 3)
#define COL_DIM_TEXT  RGB15(21, 22, 24)
#define COL_GRAY      RGB15(8, 8, 10)
#define COL_YELLOW    RGB15(28, 22, 4)
#define COL_GREEN     RGB15(6, 22, 10)
#define COL_RED       RGB15(29, 9, 9)
#define COL_KEY_BG    RGB15(9, 10, 13)
#define COL_KEY_DEL   RGB15(18, 7, 7)
#define COL_KEY_OK    RGB15(5, 16, 18)

#define BOARD_X   8
#define BOARD_Y   22
#define TILE_SIZE 20
#define TILE_GAP  2

#define KEY_X     122
#define KEY_Y     22
#define KEY_W     21
#define KEY_H     18
#define KEY_GAP   2

#define MSG_X     122
#define MSG_Y     124

enum {
    STATE_PLAYING = 0,
    STATE_WON     = 1,
    STATE_LOST    = 2
};

enum {
    MSG_NONE  = 0,
    MSG_NEED5 = 1,
    MSG_WON   = 2,
    MSG_LOST  = 3
};

static const char KEY_GRID[5][5] = {
    {'A', 'B', 'C', 'D', 'E'},
    {'F', 'G', 'H', 'I', 'J'},
    {'K', 'L', 'M', 'N', 'O'},
    {'P', 'R', 'S', 'T', 'U'},
    {'V', 'Y', 'Z', '<', '>'} /* '<' = SIL, '>' = OK */
};

static const uint8_t GLYPH_SPACE[7] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

static const uint8_t GLYPHS_AZ[26][7] = {
    {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}, /* A */
    {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}, /* B */
    {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}, /* C */
    {0x1C, 0x12, 0x11, 0x11, 0x11, 0x12, 0x1C}, /* D */
    {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}, /* E */
    {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10}, /* F */
    {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F}, /* G */
    {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}, /* H */
    {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}, /* I */
    {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C}, /* J */
    {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11}, /* K */
    {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F}, /* L */
    {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11}, /* M */
    {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11}, /* N */
    {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}, /* O */
    {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10}, /* P */
    {0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D}, /* Q */
    {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11}, /* R */
    {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E}, /* S */
    {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}, /* T */
    {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}, /* U */
    {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04}, /* V */
    {0x11, 0x11, 0x11, 0x15, 0x15, 0x1B, 0x11}, /* W */
    {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11}, /* X */
    {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04}, /* Y */
    {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F}  /* Z */
};

static const uint8_t GLYPHS_NUM[10][7] = {
    {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}, /* 0 */
    {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}, /* 1 */
    {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F}, /* 2 */
    {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E}, /* 3 */
    {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}, /* 4 */
    {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E}, /* 5 */
    {0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E}, /* 6 */
    {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08}, /* 7 */
    {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}, /* 8 */
    {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C}  /* 9 */
};

static const uint8_t GLYPH_LT[7]    = {0x02, 0x04, 0x08, 0x10, 0x08, 0x04, 0x02};
static const uint8_t GLYPH_COLON[7] = {0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00};
static const uint8_t GLYPH_BANG[7]  = {0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04};
static const uint8_t GLYPH_DASH[7]  = {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
static const uint8_t GLYPH_DOT[7]   = {0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x04};

static char board[6][5];
static uint8_t tile_state[6][5]; /* 0=bos, 1=yok(gri), 2=yanlis yer(sari), 3=dogru(yesil) */
static uint8_t key_state[26];
static const char *secret = WORDS[0];

static int cur_row = 0;
static int cur_col = 0;
static int kb_row = 0;
static int kb_col = 0;

static uint8_t game_state = STATE_PLAYING;
static uint8_t msg_mode = MSG_NONE;
static uint32_t game_num = 0;
static uint32_t streak = 0;

static uint32_t rng_state = 0x12345678u;
static uint32_t frame_counter = 0;
static uint8_t rng_seeded = 0;
static uint8_t need_full_clear = 1;
static uint8_t need_redraw = 1;

static uint32_t rng_next(void) {
    uint32_t x = rng_state;
    if (x == 0) x = 0x6D2B79F5u;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng_state = x;
    return x;
}

static void wait_vblank(void) {
    while (REG_VCOUNT >= 160) { }
    while (REG_VCOUNT < 160) { }
}

static void fill_rect(int x, int y, int w, int h, uint16_t color) {
    int x0 = x < 0 ? 0 : x;
    int y0 = y < 0 ? 0 : y;
    int x1 = x + w;
    int y1 = y + h;
    if (x1 > SCREEN_W) x1 = SCREEN_W;
    if (y1 > SCREEN_H) y1 = SCREEN_H;

    for (int py = y0; py < y1; py++) {
        int row = py * SCREEN_W;
        for (int px = x0; px < x1; px++) {
            VRAM[row + px] = color;
        }
    }
}

static void draw_border(int x, int y, int w, int h, int t, uint16_t color) {
    fill_rect(x, y, w, t, color);
    fill_rect(x, y + h - t, w, t, color);
    fill_rect(x, y, t, h, color);
    fill_rect(x + w - t, y, t, h, color);
}

static const uint8_t *get_glyph(char ch) {
    if (ch >= 'A' && ch <= 'Z') return GLYPHS_AZ[(int)(ch - 'A')];
    if (ch >= '0' && ch <= '9') return GLYPHS_NUM[(int)(ch - '0')];
    if (ch == '<') return GLYPH_LT;
    if (ch == ':') return GLYPH_COLON;
    if (ch == '!') return GLYPH_BANG;
    if (ch == '-') return GLYPH_DASH;
    if (ch == '.') return GLYPH_DOT;
    return GLYPH_SPACE;
}

static void draw_char(int x, int y, char ch, int scale, uint16_t color) {
    const uint8_t *g = get_glyph(ch);
    for (int r = 0; r < 7; r++) {
        uint8_t bits = g[r];
        for (int c = 0; c < 5; c++) {
            if (bits & (uint8_t)(1u << (4 - c))) {
                fill_rect(x + c * scale, y + r * scale, scale, scale, color);
            }
        }
    }
}

static void draw_text(int x, int y, const char *s, int scale, uint16_t color) {
    int cx = x;
    while (*s != '\0') {
        draw_char(cx, y, *s, scale, color);
        cx += 6 * scale;
        s++;
    }
}

static void draw_uint(int x, int y, uint32_t val, uint16_t color) {
    char buf[12];
    int i = 0;
    if (val == 0) {
        buf[i++] = '0';
    } else {
        char tmp[12];
        int j = 0;
        while (val > 0 && j < 11) {
            tmp[j++] = (char)('0' + (val % 10u));
            val /= 10u;
        }
        while (j > 0) {
            buf[i++] = tmp[--j];
        }
    }
    buf[i] = '\0';
    draw_text(x, y, buf, 1, color);
}

static void state_colors(uint8_t st, uint16_t default_bg, uint16_t *bg, uint16_t *fg, uint16_t *bd) {
    if (st == 3) {
        *bg = COL_GREEN;
        *fg = COL_TEXT;
        *bd = COL_GREEN;
    } else if (st == 2) {
        *bg = COL_YELLOW;
        *fg = COL_DARK_TEXT;
        *bd = COL_YELLOW;
    } else if (st == 1) {
        *bg = COL_GRAY;
        *fg = COL_DIM_TEXT;
        *bd = COL_GRAY;
    } else {
        *bg = default_bg;
        *fg = COL_TEXT;
        *bd = COL_BORDER;
    }
}

static void draw_header(void) {
    fill_rect(0, 0, SCREEN_W, 18, COL_BG);
    draw_text(8, 5, "KELIMECE", 1, COL_ACCENT);
    draw_text(116, 5, "OYUN:", 1, COL_DIM_TEXT);
    draw_uint(146, 5, game_num, COL_TEXT);
    draw_text(180, 5, "SERI:", 1, COL_DIM_TEXT);
    draw_uint(210, 5, streak, COL_GREEN);
    fill_rect(8, 16, 224, 1, COL_BORDER);
}

static void draw_board(void) {
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 5; c++) {
            int tx = BOARD_X + c * (TILE_SIZE + TILE_GAP);
            int ty = BOARD_Y + r * (TILE_SIZE + TILE_GAP);
            uint16_t bg, fg, bd;

            state_colors(tile_state[r][c], COL_TILE, &bg, &fg, &bd);
            fill_rect(tx, ty, TILE_SIZE, TILE_SIZE, bg);
            draw_border(tx, ty, TILE_SIZE, TILE_SIZE, 1, bd);

            if (game_state == STATE_PLAYING && r == cur_row && c == cur_col && cur_col < 5) {
                draw_border(tx, ty, TILE_SIZE, TILE_SIZE, 2, COL_ACCENT);
            }

            if (board[r][c] != '\0') {
                draw_char(tx + 5, ty + 3, board[r][c], 2, fg);
            }
        }
    }
}

static void draw_keyboard(void) {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            int kx = KEY_X + c * (KEY_W + KEY_GAP);
            int ky = KEY_Y + r * (KEY_H + KEY_GAP);
            char ch = KEY_GRID[r][c];
            uint16_t bg, fg, bd;

            if (ch == '<') {
                bg = COL_KEY_DEL;
                fg = COL_TEXT;
                bd = COL_KEY_DEL;
            } else if (ch == '>') {
                bg = COL_KEY_OK;
                fg = COL_TEXT;
                bd = COL_KEY_OK;
            } else {
                state_colors(key_state[(int)(ch - 'A')], COL_KEY_BG, &bg, &fg, &bd);
            }

            fill_rect(kx, ky, KEY_W, KEY_H, bg);
            draw_border(kx, ky, KEY_W, KEY_H, 1, bd);

            if (r == kb_row && c == kb_col) {
                draw_border(kx, ky, KEY_W, KEY_H, 2, COL_CURSOR);
            }

            if (ch == '>') {
                draw_text(kx + 5, ky + 5, "OK", 1, fg);
            } else {
                draw_char(kx + 8, ky + 5, ch, 1, fg);
            }
        }
    }
}

static void draw_status(void) {
    fill_rect(MSG_X, MSG_Y, 114, 34, COL_BG);

    if (msg_mode == MSG_WON) {
        draw_text(MSG_X, MSG_Y + 2, "TEBRIKLER!", 1, COL_GREEN);
        draw_text(MSG_X, MSG_Y + 12, "KELIME:", 1, COL_DIM_TEXT);
        draw_text(MSG_X + 42, MSG_Y + 12, secret, 1, COL_TEXT);
        draw_text(MSG_X, MSG_Y + 22, "START:YENI OYUN", 1, COL_ACCENT);
    } else if (msg_mode == MSG_LOST) {
        draw_text(MSG_X, MSG_Y + 2, "OYUN BITTI!", 1, COL_RED);
        draw_text(MSG_X, MSG_Y + 12, "KELIME:", 1, COL_DIM_TEXT);
        draw_text(MSG_X + 42, MSG_Y + 12, secret, 1, COL_YELLOW);
        draw_text(MSG_X, MSG_Y + 22, "START:YENI OYUN", 1, COL_ACCENT);
    } else if (msg_mode == MSG_NEED5) {
        draw_text(MSG_X, MSG_Y + 2, "5 HARF YAZIN!", 1, COL_YELLOW);
        draw_text(MSG_X, MSG_Y + 12, "A:SEC  B:SIL", 1, COL_DIM_TEXT);
        draw_text(MSG_X, MSG_Y + 22, "START:GONDER", 1, COL_DIM_TEXT);
    } else {
        draw_text(MSG_X, MSG_Y + 2, "A:SEC  B:SIL", 1, COL_DIM_TEXT);
        draw_text(MSG_X, MSG_Y + 12, "START:GONDER", 1, COL_DIM_TEXT);
        draw_text(MSG_X, MSG_Y + 22, "SELECT:YENI", 1, COL_DIM_TEXT);
    }
}

static void draw_screen(void) {
    if (need_full_clear) {
        fill_rect(0, 0, SCREEN_W, SCREEN_H, COL_BG);
        need_full_clear = 0;
    }
    draw_header();
    draw_board();
    draw_keyboard();
    draw_status();
}

static void start_new_game(void) {
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 5; c++) {
            board[r][c] = '\0';
            tile_state[r][c] = 0;
        }
    }
    for (int i = 0; i < 26; i++) {
        key_state[i] = 0;
    }
    cur_row = 0;
    cur_col = 0;
    kb_row = 0;
    kb_col = 0;
    game_state = STATE_PLAYING;
    msg_mode = MSG_NONE;
    game_num++;
    secret = WORDS[rng_next() % WORD_COUNT];
    need_full_clear = 1;
    need_redraw = 1;
}

static void delete_letter(void) {
    if (cur_col > 0) {
        cur_col--;
        board[cur_row][cur_col] = '\0';
        msg_mode = MSG_NONE;
        need_redraw = 1;
    }
}

static void submit_guess(void) {
    if (cur_col < 5) {
        msg_mode = MSG_NEED5;
        need_redraw = 1;
        return;
    }

    uint8_t counts[26];
    for (int i = 0; i < 26; i++) counts[i] = 0;

    int exact_count = 0;
    for (int i = 0; i < 5; i++) {
        if (board[cur_row][i] == secret[i]) {
            tile_state[cur_row][i] = 3;
            exact_count++;
        } else {
            tile_state[cur_row][i] = 1;
            counts[(int)(secret[i] - 'A')]++;
        }
    }

    for (int i = 0; i < 5; i++) {
        if (tile_state[cur_row][i] != 3) {
            int idx = (int)(board[cur_row][i] - 'A');
            if (counts[idx] > 0) {
                tile_state[cur_row][i] = 2;
                counts[idx]--;
            }
        }
    }

    for (int i = 0; i < 5; i++) {
        int idx = (int)(board[cur_row][i] - 'A');
        if (tile_state[cur_row][i] > key_state[idx]) {
            key_state[idx] = tile_state[cur_row][i];
        }
    }

    if (exact_count == 5) {
        game_state = STATE_WON;
        streak++;
        msg_mode = MSG_WON;
    } else if (cur_row == 5) {
        game_state = STATE_LOST;
        streak = 0;
        msg_mode = MSG_LOST;
    } else {
        cur_row++;
        cur_col = 0;
        msg_mode = MSG_NONE;
    }

    need_redraw = 1;
}

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    uint16_t keys_prev = 0;
    start_new_game();

    while (1) {
        wait_vblank();
        frame_counter++;

        if (need_redraw) {
            draw_screen();
            need_redraw = 0;
        }

        uint16_t keys_now = (uint16_t)((~REG_KEYINPUT) & 0x03FFu);
        uint16_t pressed = (uint16_t)(keys_now & (uint16_t)(~keys_prev));
        keys_prev = keys_now;

        if (pressed == 0) continue;

        if (!rng_seeded) {
            rng_state ^= (frame_counter * 2654435761u) ^ 0x9E3779B9u;
            rng_seeded = 1;
            secret = WORDS[rng_next() % WORD_COUNT];
        }

        if (game_state != STATE_PLAYING) {
            if (pressed & (KEY_START | KEY_SELECT | KEY_A)) {
                start_new_game();
            }
            continue;
        }

        if (pressed & KEY_RIGHT) {
            kb_col = (kb_col + 1) % 5;
            need_redraw = 1;
        } else if (pressed & KEY_LEFT) {
            kb_col = (kb_col + 4) % 5;
            need_redraw = 1;
        } else if (pressed & KEY_DOWN) {
            kb_row = (kb_row + 1) % 5;
            need_redraw = 1;
        } else if (pressed & KEY_UP) {
            kb_row = (kb_row + 4) % 5;
            need_redraw = 1;
        } else if (pressed & KEY_B) {
            delete_letter();
        } else if (pressed & KEY_START) {
            submit_guess();
        } else if (pressed & KEY_SELECT) {
            streak = 0;
            start_new_game();
        } else if (pressed & KEY_A) {
            char ch = KEY_GRID[kb_row][kb_col];
            if (ch == '<') {
                delete_letter();
            } else if (ch == '>') {
                submit_guess();
            } else if (cur_col < 5) {
                board[cur_row][cur_col++] = ch;
                msg_mode = MSG_NONE;
                need_redraw = 1;
            }
        }
    }

    return 0;
}

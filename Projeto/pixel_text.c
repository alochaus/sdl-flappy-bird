// Utilitários de desenho para as telas de vitória e créditos:
//   * fonte bitmap 5x7 (A-Z, 0-9 e pontuação, com acentos do português),
//     para desenhar texto sem depender de SDL_ttf;
//   * "pixel art" feita em código (troféu e medalha), já que o sprite sheet
//     do jogo (assets/textures.png) não tem esses desenhos.
//
// Este arquivo é incluído por main.c (como o queue.c), então o comando de
// compilação continua o mesmo.

#include <string.h>
#include <SDL2/SDL.h>

// ---------------------------------------------------------------- FONTE ---
// Cada letra tem 7 linhas de 5 bits (o bit mais à esquerda é o 0x10).
static const char FONT_CHARS[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 !.,:-'?_/";
static const unsigned char FONT_DATA[][7] = {
    {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}, /* A */
    {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}, /* B */
    {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}, /* C */
    {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E}, /* D */
    {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}, /* E */
    {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10}, /* F */
    {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E}, /* G */
    {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}, /* H */
    {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}, /* I */
    {0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C}, /* J */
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
    {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F}, /* Z */
    {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}, /* 0 */
    {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}, /* 1 */
    {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F}, /* 2 */
    {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E}, /* 3 */
    {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}, /* 4 */
    {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E}, /* 5 */
    {0x0E, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x0E}, /* 6 */
    {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08}, /* 7 */
    {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}, /* 8 */
    {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E}, /* 9 */
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, /*   */
    {0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04}, /* ! */
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C}, /* . */
    {0x00, 0x00, 0x00, 0x00, 0x0C, 0x04, 0x08}, /* , */
    {0x00, 0x0C, 0x0C, 0x00, 0x0C, 0x0C, 0x00}, /* : */
    {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00}, /* - */
    {0x04, 0x04, 0x08, 0x00, 0x00, 0x00, 0x00}, /* ' */
    {0x0E, 0x11, 0x01, 0x02, 0x04, 0x00, 0x04}, /* ? */
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F}, /* _ */
    {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10}, /* / */
};

enum { ACC_NONE, ACC_ACUTE, ACC_CIRCUMFLEX, ACC_TILDE, ACC_CEDILLA };

// Acentos desenhados acima da letra (2 linhas) e a cedilha abaixo (2 linhas).
static const unsigned char ACCENT_ABOVE[3][2] = {
    {0x02, 0x04},   // agudo       ...#. / ..#..
    {0x04, 0x0A},   // circunflexo ..#.. / .#.#.
    {0x0D, 0x16},   // til         .##.# / #.##.
};
static const unsigned char CEDILLA[2] = {0x04, 0x0C};

// Lê o próximo caractere de uma string UTF-8 e devolve o índice da letra em
// FONT_DATA, mais o acento (se houver). Minúsculas viram maiúsculas.
static int next_glyph(const char **p, int *accent)
{
    unsigned char c = (unsigned char)**p;
    *accent = ACC_NONE;

    if (c < 0x80)
    {
        (*p)++;
        if (c >= 'a' && c <= 'z')
            c -= 32;
        const char *found = c ? strchr(FONT_CHARS, c) : NULL;
        return found ? (int)(found - FONT_CHARS) : (int)(strchr(FONT_CHARS, '?') - FONT_CHARS);
    }

    // Letras acentuadas do português ocupam 2 bytes (0xC3 0x??).
    unsigned char b = (unsigned char)(*p)[1];
    int len = (c >= 0xC0 && b != 0) ? 2 : 1;
    char base = '?';

    if (c == 0xC3)
    {
        if (b >= 0xA0)
            b -= 0x20;   // minúscula -> maiúscula
        switch (b)
        {
        case 0x81: base = 'A'; *accent = ACC_ACUTE; break;       // Á
        case 0x82: base = 'A'; *accent = ACC_CIRCUMFLEX; break;  // Â
        case 0x83: base = 'A'; *accent = ACC_TILDE; break;       // Ã
        case 0x87: base = 'C'; *accent = ACC_CEDILLA; break;     // Ç
        case 0x89: base = 'E'; *accent = ACC_ACUTE; break;       // É
        case 0x8A: base = 'E'; *accent = ACC_CIRCUMFLEX; break;  // Ê
        case 0x8D: base = 'I'; *accent = ACC_ACUTE; break;       // Í
        case 0x93: base = 'O'; *accent = ACC_ACUTE; break;       // Ó
        case 0x94: base = 'O'; *accent = ACC_CIRCUMFLEX; break;  // Ô
        case 0x95: base = 'O'; *accent = ACC_TILDE; break;       // Õ
        case 0x9A: base = 'U'; *accent = ACC_ACUTE; break;       // Ú
        }
    }

    *p += len;
    return (int)(strchr(FONT_CHARS, base) - FONT_CHARS);
}

// Preenche os bits de uma linha (5 colunas), juntando pixels vizinhos num
// retângulo só para gastar menos chamadas de desenho.
static void fill_bit_rows(SDL_Renderer *ren, const unsigned char *rows, int nrows, int x, int y, int s)
{
    for (int r = 0; r < nrows; r++)
    {
        int c = 0;
        while (c < 5)
        {
            if (!(rows[r] & (0x10 >> c)))
            {
                c++;
                continue;
            }
            int start = c;
            while (c < 5 && (rows[r] & (0x10 >> c)))
                c++;
            SDL_Rect run = {x + start * s, y + r * s, (c - start) * s, s};
            SDL_RenderFillRect(ren, &run);
        }
    }
}

// Largura em pixels do texto com a escala `s` (cada letra: 5 colunas + 1 de espaço).
int text_width(const char *text, int s)
{
    int accent, n = 0;
    while (*text)
    {
        next_glyph(&text, &accent);
        n++;
    }
    return n ? n * 6 * s - s : 0;
}

static void draw_text_at(SDL_Renderer *ren, const char *text, int x, int y, int s, SDL_Color color)
{
    int accent;

    SDL_SetRenderDrawColor(ren, color.r, color.g, color.b, SDL_ALPHA_OPAQUE);
    while (*text)
    {
        int glyph = next_glyph(&text, &accent);

        fill_bit_rows(ren, FONT_DATA[glyph], 7, x, y, s);
        if (accent >= ACC_ACUTE && accent <= ACC_TILDE)
            fill_bit_rows(ren, ACCENT_ABOVE[accent - ACC_ACUTE], 2, x, y - 3 * s, s);
        else if (accent == ACC_CEDILLA)
            fill_bit_rows(ren, CEDILLA, 2, x, y + 7 * s, s);

        x += 6 * s;
    }
}

// Desenha `text` centralizado horizontalmente em `center_x`, com a borda
// superior das letras em `y`. Acentos ocupam até 3*s pixels acima de `y`.
// Com `shadow`, desenha antes uma sombra marrom deslocada (estilo Flappy Bird).
void draw_text(SDL_Renderer *ren, const char *text, int center_x, int y, int s, SDL_Color color, int shadow)
{
    int x = center_x - text_width(text, s) / 2;

    if (shadow)
    {
        SDL_Color dark = {0x54, 0x38, 0x00, 0xFF};
        draw_text_at(ren, text, x + s, y + s, s, dark);
    }
    draw_text_at(ren, text, x, y, s, color);
}

// ------------------------------------------------------------ PIXEL ART ---
#define TROPHY_W 16
#define TROPHY_H 16
static const char *const TROPHY_ART[TROPHY_H] = {
    "................",
    ".OOOOOOOOOOOOOO.",
    "OOYYYYYYYYWWYYOO",
    "OYOYYYYYYYWYYYOY",
    "OYOYYYYYYYWYYYOY",
    "OYOYYYYYYYWYYYOY",
    ".OOYYYYYYYYYYYOO",
    "..OYYYYYYYYYYDO.",
    "...OYYYYYYYYDO..",
    "....OYYYYYYDO...",
    ".....OOYYYDOO...",
    "......OYYDO.....",
    "......OYYDO.....",
    ".....OOYYDOO....",
    "....OYYYYYDDO...",
    "...OSSSSSSSSSO.."
};
#define MEDAL_W 15
#define MEDAL_H 18
static const char *const MEDAL_ART[MEDAL_H] = {
    "..RRR....BBB...",
    "...RRR..BBB....",
    "....RRRBBB.....",
    ".....RRBB......",
    ".....RRBB......",
    "....OOOOOO.....",
    "...OYYYYYYO....",
    "..OYYWWYYYYO...",
    "..OYWYYYYYYO...",
    ".OYYWYYYYYYYO..",
    ".OYYYYYOOYYYO..",
    ".OYYYYOYYOYYO..",
    ".OYYYYYOOYYYO..",
    ".OYYYYYYYYYDO..",
    "..OYYYYYYYDO...",
    "..OYYYYYYDDO...",
    "...ODYYDDDO....",
    "....OOOOOO....."
};

static int art_color(char c, SDL_Color *out)
{
    switch (c)
    {
    case 'O': *out = (SDL_Color){0x7A, 0x4A, 0x08, 0xFF}; return 1;  // contorno
    case 'Y': *out = (SDL_Color){0xF8, 0xC8, 0x28, 0xFF}; return 1;  // ouro
    case 'W': *out = (SDL_Color){0xFF, 0xF4, 0xB0, 0xFF}; return 1;  // brilho
    case 'D': *out = (SDL_Color){0xD8, 0x98, 0x10, 0xFF}; return 1;  // sombra do ouro
    case 'S': *out = (SDL_Color){0x8A, 0x5A, 0x20, 0xFF}; return 1;  // base de madeira
    case 'R': *out = (SDL_Color){0xD8, 0x28, 0x28, 0xFF}; return 1;  // fita vermelha
    case 'B': *out = (SDL_Color){0x28, 0x58, 0xC8, 0xFF}; return 1;  // fita azul
    }
    return 0;  // '.' = transparente
}

// Desenha uma arte (w x h caracteres) com o canto superior esquerdo em (x, y),
// onde cada caractere vira um quadrado de `s` pixels.
void draw_pixel_art(SDL_Renderer *ren, const char *const *art, int w, int h, int x, int y, int s)
{
    for (int row = 0; row < h; row++)
    {
        for (int col = 0; col < w; col++)
        {
            SDL_Color color;
            if (!art_color(art[row][col], &color))
                continue;
            SDL_SetRenderDrawColor(ren, color.r, color.g, color.b, SDL_ALPHA_OPAQUE);
            SDL_Rect px = {x + col * s, y + row * s, s, s};
            SDL_RenderFillRect(ren, &px);
        }
    }
}

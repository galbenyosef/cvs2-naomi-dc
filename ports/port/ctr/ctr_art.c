/*
 * ctr_art.c  The bottom screen's drawing in CvS2's look (port/sdl/front_art.c): its ground (the yellow diamonds'
 * picture, port/sdl/front_ground.c), diamonds, logo, and its own font read from the player's files, text on a dark
 * panel. The version chooser, and what the options draw with.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <3ds.h>

#include "naomi_host.h"
#include "front_art.h"
#include "ctr_front.h"
#include "ctr_render.h"

/* the bottom screen: 320 by 240, RGB565, a column at a time from the bottom */
static u16 rgb565(u32 c) {
    return (u16)((c >> 8 & 0xF800) | (c >> 5 & 0x07E0) | (c >> 3 & 0x1F));
}

static void plot(void* to, int x, int y, uint32_t rgb, int alpha) {
    u16* p;
    if (x < 0 || x >= 320 || y < 0 || y >= 240) {
        return;
    }
    p = (u16*)to + x * 240 + 239 - y;
    if (alpha < 255) {
        u32 was = *p, r = (was >> 11) * 255 / 31, g = (was >> 5 & 63) * 255 / 63, b = (was & 31) * 255 / 31;
        r += ((int)(rgb >> 16 & 255) - (int)r) * alpha / 255;
        g += ((int)(rgb >> 8 & 255) - (int)g) * alpha / 255;
        b += ((int)(rgb & 255) - (int)b) * alpha / 255;
        rgb = r << 16 | g << 8 | b;
    }
    *p = rgb565(rgb);
}

/* drawn here, then shown at once: the screen has one framebuffer, read by the display as it is drawn, so a screen
   drawn in place shows half drawn (the ground over the buttons) and in blocks as the cache writes it back */
static u16 drawn[320 * 240];

u16* ctr_art_bottom(void) {
    return drawn;
}

void ctr_art_flush(void) {
    u16* fb = (u16*)gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);
    memcpy(fb, drawn, sizeof drawn);
    GSPGPU_FlushDataCache(fb, sizeof drawn);
}

/* a touch steadied: the panel's first reading after the finger lands is its least sure and is passed over, and a
   reading must hold for TOUCH_STEADY frames to change the box held, so a touch shaking at a box's edge or sliding as
   the finger lifts keeps it. Only the box first touched can be held, and it acts when let go */
enum { TOUCH_STEADY = 3 };

int ctr_touch(CTR_TOUCH* s, int (*at)(const void* ctx, int x, int y), const void* ctx, int* act) {
    *act = -1;
    if (hidKeysHeld() & KEY_TOUCH) {
        touchPosition t;
        int now;
        hidTouchRead(&t);
        now = at(ctx, t.px, t.py);
        if (s->readings++ == 0) {
            s->first = s->box = now;        /* the box if the finger goes at once */
            s->latched = 0;
            return -1;
        }
        if (!s->latched) {
            s->latched = 1;
            s->first = s->box = now;
            s->changing = 0;
            return s->box;
        }
        now = now == s->first ? now : -1;
        if (now == s->box) {
            s->changing = 0;
        } else if (++s->changing >= TOUCH_STEADY) {
            s->box = now;
            s->changing = 0;
        }
        return s->box;
    }
    if (s->readings > 0) {
        *act = s->box;
    }
    s->readings = 0;
    s->box = -1;
    return -1;
}

/* the font: from the disc's files or the arcade's image, else through the disc's pack once it is read in place */
void ctr_art_font(void) {
    static int tried, packed;
    const ConsoleFont* font = &consoleGetDefault()->font;
    front_font_fallback(font->gfx, font->asciiOffset, font->numChars);
    if (!front_font_ready() && tried < 4) {
        tried += !front_font_load();
    }
    if (!front_font_ready() && !packed && dc_image_mounted()) {
        uint8_t* buf = malloc(FRONT_FONT_BYTES);
        packed = 1;
        if (buf != NULL && dc_gd_read_file("FONT.BIN", buf, FRONT_FONT_BYTES) == FRONT_FONT_BYTES) {
            front_font_from(buf, "the disc's FONT.BIN");
        }
        free(buf);
    }
}

void ctr_art_fill(u16* fb, int x0, int y0, int w, int h, u32 c) {
    u16 v = rgb565(c);
    int x, y;
    for (x = x0 < 0 ? 0 : x0; x < x0 + w && x < 320; x++) {
        for (y = y0 < 0 ? 0 : y0; y < y0 + h && y < 240; y++) {
            fb[x * 240 + 239 - y] = v;
        }
    }
}

/* the picture made for the top screen's 400 columns: the bottom screen shows its middle 320 */
void ctr_art_ground(u16* fb) {
    front_background(plot, fb, 0, 0, 320, 240, 40, 0);
}

/* a black button with a coloured diamond at its left and s beside it; brighter while touched */
void ctr_art_button(u16* fb, int x, int y, int w, int h, const char* s, u32 diamond, int down) {
    int r = h / 4, size = 14, left = 8 + 2 * r, room = w - left - 4;
    while (size > 10 && front_text_width(s, size) > room) {
        size--;
    }
    front_box(plot, fb, x, y, w, h, down ? 0x483868 : 0x000000, down ? 0xFFFFFF : FRONT_ORANGE, 2);
    front_diamond(plot, fb, x + 6 + r, y + h / 2, r, diamond);
    front_text_centred(plot, fb, x + left, room, y + (h - size) / 2, s, FRONT_YELLOW, size, 0);
}

void ctr_art_text(u16* fb, int x, int y, const char* s, u32 c, int size) {
    front_shade(plot, fb, x - 3, y - 2, front_text_width(s, size) + 6, size + 4);
    front_text(plot, fb, x, y, s, c, size, 0);
}

void ctr_art_label(u16* fb, int x, int y, int w, int h, const char* s, u32 c, int size) {
    int tw = front_text_width(s, size);
    front_shade(plot, fb, x + (w - tw) / 2 - 3, y + (h - size) / 2 - 2, tw + 6, size + 4);
    front_text_centred(plot, fb, x, w, y + (h - size) / 2, s, c, size, 0);
}

void ctr_art_cell(u16* fb, int x, int y, char c, u32 colour, int size) {
    front_cell(plot, fb, x, y, c, colour, size);
}

void ctr_art_logo(u16* fb, int x, int y, int h) {
    front_logo(plot, fb, x < 0 ? (320 - front_logo_width(h)) / 2 : x, y, h);
}

/* the chooser: the logo, and two choices, player 1's red diamond and player 2's blue: NAOMI and DREAMCAST, or the
   arcade's two discs */
enum { CHOICE_Y = 128, CHOICE_W = 150, CHOICE_H = 62 };
static const int choice_x[2] = { 6, 164 };
static const char* const versions[2][2] = { { "NAOMI", "the arcade" }, { "DREAMCAST", "Japanese disc" } };
static const char* const discs[2][2] = { { "GDL-0007A", "Japan" }, { "GDL-0008", "USA" } };
static const char* const english[2][2] = { { "INSTALL", "patch 1.2" }, { "PLAY", "Japanese" } };

static void draw_choice(int chosen, const char* title, const char* const (*names)[2]) {
    u16* fb = ctr_art_bottom();
    int i;
    ctr_art_font();
    ctr_art_ground(fb);
    ctr_art_logo(fb, -1, 2, 104);
    ctr_art_label(fb, 0, 108, 320, 14, title, 0xFFFFFF, 12);
    for (i = 0; i < 2; i++) {
        int on = i == chosen, x = choice_x[i];
        front_box(plot, fb, x, CHOICE_Y, CHOICE_W, CHOICE_H, 0x000000, on ? FRONT_YELLOW : 0x484058, 2);
        front_diamond(plot, fb, x + 15, CHOICE_Y + CHOICE_H / 2, 9, i ? FRONT_BLUE : FRONT_RED);
        front_text(plot, fb, x + 30, CHOICE_Y + 14, names[i][0], on ? FRONT_YELLOW : 0x8088A0, 13, 1);
        front_text(plot, fb, x + 30, CHOICE_Y + 36, names[i][1], on ? 0xFFFFFF : 0x8088A0, 10, 0);
    }
    ctr_art_label(fb, 0, 206, 320, 10, "Touch one, or LEFT, RIGHT and A", 0xC0C8D8, 10);
    ctr_art_flush();
}

/* the box at the touch's x, y: 0, 1, or -1 for neither */
static int at_choice(int x, int y) {
    int i;
    for (i = 0; i < 2; i++) {
        if (x >= choice_x[i] && x < choice_x[i] + CHOICE_W && y >= CHOICE_Y && y < CHOICE_Y + CHOICE_H) {
            return i;
        }
    }
    return -1;
}

/* one of names, current first: a box touched, or left or right and A; -1 for neither (cancel: B, or START at the
   start) */
static int choose(int current, const char* title, u32 cancel, const char* const (*names)[2]) {
    int chosen = current, shown = -1, touched = -2, result = -1;
    while (aptMainLoop()) {
        u32 down;
        hidScanInput();
        down = hidKeysDown();
        if (down & cancel) {
            break;
        }
        if (down & KEY_A) {
            result = chosen;
            break;
        }
        if (down & (KEY_LEFT | KEY_RIGHT)) {
            chosen = (down & KEY_RIGHT) != 0;
        }
        if (hidKeysHeld() & KEY_TOUCH) {
            touchPosition t;
            hidTouchRead(&t);
            if (touched == -2) {
                touched = at_choice(t.px, t.py) >= 0 ? 0 : -1;
            }
            if (touched >= 0 && at_choice(t.px, t.py) >= 0) {
                chosen = touched = at_choice(t.px, t.py);
            }
        } else if (touched != -2) {
            if (touched >= 0) {
                result = touched;
                break;
            }
            touched = -2;
        }
        if (chosen != shown || ctr_bottom_lost) {
            ctr_bottom_lost = 0;
            draw_choice(chosen, title, names);
            shown = chosen;
        }
        gspWaitForVBlank();
        ctr_render_alive();
    }
    return result;
}

/* at the start: 0 arcade, 1 Dreamcast, -1 quit (START) */
int ctr_ask(const char* text) {
    int result;
    host_log("%s", text);
    result = choose(0, "Which version?", KEY_START, versions);
    consoleClear();
    return result;
}

/* the chooser alone, while the game waits: 0, 1, or -1 for neither (B) */
int ctr_ask_bottom(int current) {
    return choose(current, "Switch to", KEY_B, versions);
}

/* the English patch found: 1 install it, 0 play in Japanese, -1 not now (START) */
int ctr_ask_english(const char* text) {
    int result;
    if (getenv("CVS2_FRAMES") != NULL) {
        return -1;
    }
    host_log("%s", text);
    printf("\x1b[2J%s\n", text);
    result = choose(0, "English patch 1.2 found", KEY_START, english);
    consoleClear();
    return result < 0 ? -1 : result == 0;
}

/* the arcade's disc: 0 GDL-0007A, 1 GDL-0008, or -1 for neither (B) */
int ctr_ask_disc(int current) {
    return choose(current, "Which disc?", KEY_B, discs);
}

/* the pillars drawn on the top screen's 400 by 240, each bar 40 wide: the left's columns 0 to 39, the right's 360 to
   399, 0xRRGGBB, from the same picture as the bottom screen's ground */
enum { TOP_W = 400, TOP_H = 240, PILLAR_W = 40 };

typedef struct {
    u32* px;
    int x0;
} PILLAR;

static void pillar_plot(void* to, int x, int y, uint32_t rgb, int alpha) {
    PILLAR* p = to;
    u32* t;
    int k;
    if (x < p->x0 || x >= p->x0 + PILLAR_W || y < 0 || y >= TOP_H) {
        return;
    }
    t = &p->px[y * PILLAR_W + x - p->x0];
    if (alpha < 255) {
        u32 out = 0;
        for (k = 0; k < 24; k += 8) {
            int a = (int)(*t >> k & 255), b = (int)(rgb >> k & 255);
            out |= (u32)(a + (b - a) * alpha / 255) << k;
        }
        rgb = out;
    }
    *t = rgb;
}

/* x, y's place in a tiled picture w wide */
static int tiled(int x, int y, int w) {
    int m = 0, b;
    for (b = 0; b < 3; b++) {
        m |= (x >> b & 1) << 2 * b | (y >> b & 1) << (2 * b + 1);
    }
    return ((y >> 3) * (w >> 3) + (x >> 3)) * 64 + m;
}

/* the pillars in the bars beside the game, as the render target has them: the screen's columns as its rows, bar of
   them to a bar, in 8x8 tiles, R G B A; the left bar's rows, then the right's. The ground's yellow diamonds, player
   1's red diamond at the left and player 2's blue at the right. NULL with pillars = off in
   cvs2.cfg (or CVS2_PILLARS=0), or when there is no memory */
u32* ctr_art_pillars(int target_w, int bar) {
    const char* off = getenv("CVS2_PILLARS") != NULL ? getenv("CVS2_PILLARS") : config_get("pillars");
    PILLAR side[2] = { { NULL, 0 }, { NULL, TOP_W - PILLAR_W } };
    int across = bar / PILLAR_W, down = target_w / TOP_H, s, r, c;
    u32* out;
    if ((off != NULL && (strcmp(off, "0") == 0 || strcmp(off, "off") == 0)) || across < 1 || down < 1) {
        return NULL;
    }
    side[0].px = malloc(2 * PILLAR_W * TOP_H * sizeof(u32));
    out = side[0].px != NULL ? linearAlloc((size_t)2 * bar * target_w * 4) : NULL;
    if (out == NULL) {
        free(side[0].px);
        return NULL;
    }
    side[1].px = side[0].px + PILLAR_W * TOP_H;
    front_background(pillar_plot, &side[0], 0, 0, PILLAR_W, TOP_H, 0, 0);
    front_diamond(pillar_plot, &side[0], 20, 168, 18, FRONT_RED);
    front_background(pillar_plot, &side[1], TOP_W - PILLAR_W, 0, PILLAR_W, TOP_H, TOP_W - PILLAR_W, 0);
    front_diamond(pillar_plot, &side[1], TOP_W - 20, 72, 18, FRONT_BLUE);
    for (s = 0; s < 2; s++) {
        for (r = 0; r < bar; r++) {
            for (c = 0; c < target_w; c++) {
                u32 rgb = side[s].px[(TOP_H - 1 - c / down) * PILLAR_W + r / across];
                out[s * bar * target_w + tiled(c, r, target_w)] = rgb << 8 | 0xFF;
            }
        }
    }
    free(side[0].px);
    GSPGPU_FlushDataCache(out, (u32)(2 * bar * target_w * 4));
    return out;
}

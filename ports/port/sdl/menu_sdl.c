/*
 * menu_sdl.c  The controls screen (F1): each player's keys and buttons, the picture's settings, full screen, the arcade's free play
 * or the Dreamcast's unlock, the sound's limiter, output and mode, the Dreamcast's language, the arcade disc (in a build with the US disc's game), netplay
 * (netmenu_sdl.c), and exit, over the paused game
 */

#include <stdio.h>
#include <string.h>

#include "sdl_front.h"

#include "aica.h"
#include "naomi_host.h"
#include "rd.h"
#include "input_sdl.h"
#include "menu_sdl.h"
#include "menu_font.h"
#ifdef CVS2_NETPLAY
#include "netmenu_sdl.h"
#endif

enum { SCALE = 2, CW = 6 * SCALE, CH = 16, LEFT = 32, TOP = 16 };     /* 29 lines, more a line closer */

#define WHITE 0xFFFFFFFFu
#define YELLOW 0xFFFFE040u
#define GREY 0xFFA0A0A0u

static uint32_t* dst;
static int dst_w, dst_h, line_h = CH;

static void draw_text(int col, int line, const char* s, uint32_t color) {
    int x = LEFT + col * CW;
    for (; *s != 0 && x + CW <= dst_w - LEFT / 2; s++, x += CW) {
        char c[2] = { *s, 0 };
        menu_text(dst, dst_w, dst_h, x, TOP + line * line_h, c, color, SCALE);
    }
}

static const char* const labels[ACTIONS] = {
    "UP", "DOWN", "LEFT", "RIGHT", "LIGHT PUNCH", "MEDIUM PUNCH", "HEAVY PUNCH",
    "LIGHT KICK", "MEDIUM KICK", "HEAVY KICK", "START", "COIN",
};

enum {
    ROW_RENDERER = ACTIONS, ROW_PICTURE, ROW_SPRITES, ROW_HUD, ROW_SCALE, ROW_FULL, ROW_FREEPLAY, ROW_SOUND, ROW_OUTPUT,
    ROW_MODE,
#ifdef CVS2_DC
    ROW_LANGUAGE,
#endif
#ifdef CVS2_US
    ROW_DISC,
#endif
    ROW_DEFAULTS,
#ifdef CVS2_NETPLAY
    ROW_NETPLAY,
#endif
    ROW_DONE, ROW_EXIT, ROWS
};

/* the scaling (main_sdl.c's) and the borders round a picture smaller than the window */
static const struct {
    const char* name;
    int mode, pillars;
} scales[] = {
    { "integer, pillars", 1, 1 }, { "integer, black", 1, 0 }, { "fit, pillars", 0, 1 }, { "fit, black", 0, 0 },
    { "stretch", 2, 1 },
};
enum { SCALES = sizeof scales / sizeof scales[0] };

static int scale_now(void) {
    const char* p = config_get("pillars");
    int pillars = p == NULL || strcmp(p, "off") != 0, i;
    for (i = 0; i < SCALES; i++) {
        if (scales[i].mode == scale_mode() && (scales[i].mode == 2 || scales[i].pillars == pillars)) {
            return i;
        }
    }
    return 0;
}

static void change_scale(int way) {
    int now = (scale_now() + way + SCALES) % SCALES;
    if (scales[now].mode != 2) {
        config_set("pillars", scales[now].pillars ? "on" : "off");
    }
    scale_set(scales[now].mode);
}

/* a row left out: the sound's mode but on Windows; the Dreamcast's language with no English patch there */
static int row_hidden(int a) {
#ifdef CVS2_DC
    return (a == ROW_MODE && sdl_audio_mode() < 0) || (a == ROW_LANGUAGE && !host_english_found);
#else
    return a == ROW_MODE && sdl_audio_mode() < 0;
#endif
}

static int row_line(int a) {
    int i, line = 2;
    for (i = 0; i < a; i++) {
        line += !row_hidden(i);
    }
    return line;
}

static const char* const pictures[] = { "exact", "fast", "lite+fast", "fast+half" };
enum { PICTURES = sizeof pictures / sizeof pictures[0] };

static const char* picture(void) {
    return config_get("render") != NULL ? config_get("render") : "exact";
}

/* the GPU's: its resolution and aa */
static const struct {
    const char *name, *resolution, *aa;
} gpu_pictures[] = {
    { "auto", "auto", "1" }, { "auto, aa 2x", "auto", "2" }, { "auto, aa 3x", "auto", "3" }, { "auto, aa 4x", "auto", "4" },
    { "1x, the arcade's", "1", "1" },
};
enum { GPU_PICTURES = sizeof gpu_pictures / sizeof gpu_pictures[0] };

static int gpu_picture(void) {
    const char* r = config_get("resolution") != NULL ? config_get("resolution") : "auto";
    const char* a = config_get("aa") != NULL ? config_get("aa") : "1";
    int i;
    for (i = 0; i < GPU_PICTURES; i++) {
        if (strcmp(r, gpu_pictures[i].resolution) == 0 && strcmp(a, gpu_pictures[i].aa) == 0) {
            return i;
        }
    }
    return -1;
}

static const char* const sprite_modes[] = { "sharp", "smooth", "pixel", "arcade" };
enum { SPRITE_MODES = sizeof sprite_modes / sizeof sprite_modes[0] };

static int sprites(void) {
    const char* s = config_get("sprites") != NULL ? config_get("sprites") : "sharp";
    int i;
    for (i = 0; i < SPRITE_MODES; i++) {
        if (strcmp(s, sprite_modes[i]) == 0) {
            return i;
        }
    }
    return 0;
}

static void change_sprites(int way) {
    config_set("sprites", sprite_modes[(sprites() + way + SPRITE_MODES) % SPRITE_MODES]);
#ifdef CVS2_SDL3
    view_settings();
#endif
}

static const char* const hud_modes[] = { "arcade", "smooth", "sharp" };
enum { HUD_MODES = sizeof hud_modes / sizeof hud_modes[0] };

static const char* hud(void) {
    return config_get("hud") != NULL ? config_get("hud") : "arcade";
}

static void change_hud(int way) {
    int i, now = 0;
    for (i = 0; i < HUD_MODES; i++) {
        if (strcmp(hud(), hud_modes[i]) == 0) {
            now = i;
        }
    }
    config_set("hud", hud_modes[(now + way + HUD_MODES) % HUD_MODES]);
#ifdef CVS2_SDL3
    view_settings();
#endif
}

static void change_picture(int way) {
    int i, now = -1;
#ifdef CVS2_SDL3
    if (renderer_kind() != RENDERER_SOFT) {
        now = gpu_picture();
        now = now < 0 ? 0 : (now + way + GPU_PICTURES) % GPU_PICTURES;
        config_set("resolution", gpu_pictures[now].resolution);
        config_set("aa", gpu_pictures[now].aa);
        view_settings();
        return;
    }
#endif
    for (i = 0; i < PICTURES; i++) {
        if (strcmp(picture(), pictures[i]) == 0) {
            now = i;
        }
    }
    now = now < 0 ? 0 : (now + way + PICTURES) % PICTURES;
    config_set("render", pictures[now]);
    rd_quality(pictures[now]);
}

/* free play, the arcade's, at once; the Dreamcast's unlock, from the next game on; both kept in cvs2.cfg */
static int arcade(void) {
    return strstr(game_title(), "Arcade") != NULL;
}

static void change_freeplay(void) {
    if (arcade()) {
        host_set_freeplay(!host_freeplay);
        config_set("freeplay", host_freeplay ? "on" : "off");
    } else {
        host_unlock = !host_unlock;
        config_set("unlock", host_unlock ? "all" : "earned");
    }
}

/* the sound's limiter (aica.c), at once, kept in cvs2.cfg as sound_limit; off by default, the board's mix exactly */
static void change_sound(void) {
    aica_set_limit(!aica_limit());
    config_set("sound_limit", aica_limit() ? "on" : "off");
}

/* the sound's output (sdl_audio.c), at once, kept in cvs2.cfg as audio_device: the default, then each output SDL
   lists, by its name */
static const char* output(void) {
    const char* name = config_get("audio_device");
    return name != NULL && name[0] != 0 ? name : "default";
}

static void change_output(int way) {
    int n = sdl_audio_outputs(), i, now = -1;
    for (i = 0; i < n; i++) {
        if (strcmp(output(), sdl_audio_output(i)) == 0) {
            now = i;
        }
    }
    now = (now + 1 + way + n + 1) % (n + 1) - 1;    /* -1, the default */
    config_set("audio_device", sdl_audio_output(now));
    sdl_audio_use(output());
}

/* the sound's mode (sdl_audio.c), at once, kept in cvs2.cfg as audio_exclusive: exclusive (on, the default) or
   shared */
static void change_mode(void) {
    config_set("audio_exclusive", sdl_audio_mode() == AUDIO_SHARED ? "on" : "off");
    sdl_audio_mode_changed();
}

#ifdef CVS2_US
/* the arcade disc, cvs2.cfg's version, from the arcade's next start: auto (the one found, GDL-0007A when both are),
   GDL-0007A or the US disc's GDL-0008 */
static const char* const discs[] = { "auto", "0007a", "0008" };

static int disc(void) {
    int v = naomi_version_parse(config_get("version"));
    return v < 0 ? NAOMI_AUTO : v;
}

static void change_disc(int way) {
    config_set("version", discs[(disc() + way + 3) % 3]);
}
#endif

#ifdef CVS2_DC
/* the Dreamcast's language, cvs2.cfg's language, from its next start: ja, or en with Derek Pascarella's English patch
   (port/dc/dc_eng.c: installed then from a .dcp beside the disc or the program) */
static int english_set(void) {
    const char* l = config_get("language");
    return l != NULL && strcmp(l, "en") == 0;
}

static void change_language(void) {
    config_set("language", english_set() ? "ja" : "en");
}
#endif

static const char* renderer_note;

/* GPU, GL and SOFT in turn (dir 1 or -1); the GPU falls to OpenGL and OpenGL to SOFT where they can't start */
static void change_renderer(int dir) {
#ifdef CVS2_SDL3
    int want = (renderer_kind() + (dir < 0 ? 1 : 2)) % 3;
    int now = renderer_set(want);
    config_set("renderer", now == RENDERER_SOFT ? "soft" : want == RENDERER_GL ? "gl" : "gpu");
    renderer_note = now == want           ? NULL
                    : now == RENDERER_GL  ? "NO VULKAN OR D3D12"
                    : want == RENDERER_GL ? "NO OPENGL"
                                          : "NO GPU OR OPENGL";
#else
    (void)dir;
    renderer_note = "THE SDL3 BUILD'S";
#endif
}

static const char* setting(int a, char* buf, size_t size) {
    size_t i;
    if (a == ROW_RENDERER) {
        static const char* const kinds[] = { "SOFT", "GL", "GPU" };
        snprintf(buf, size, "%s%s%s", kinds[renderer_kind()], renderer_note != NULL ? "  " : "",
                 renderer_note != NULL ? renderer_note : "");
    } else if (a == ROW_SPRITES) {
        snprintf(buf, size, "%s%s", sprite_modes[sprites()], renderer_gpu() ? "" : "  (GPU ONLY)");
    } else if (a == ROW_HUD) {
        snprintf(buf, size, "%s%s", hud(), renderer_gpu() ? "" : "  (GPU ONLY)");
    } else if (a == ROW_SCALE) {
        snprintf(buf, size, "%s", scales[scale_now()].name);
    } else if (a == ROW_FULL) {
        static const char* const kinds[] = { "OFF", "DESKTOP", "EXCLUSIVE" };
        snprintf(buf, size, "%s", kinds[fullscreen_kind()]);
    } else if (a == ROW_FREEPLAY) {
        snprintf(buf, size, "%s", arcade() ? (host_freeplay ? "ON" : "OFF") : host_unlock ? "ALL" : "EARNED");
    } else if (a == ROW_SOUND) {
        snprintf(buf, size, "%s", aica_limit() ? "ON" : "OFF");
    } else if (a == ROW_OUTPUT) {
        /* N/A: not there or didn't open, the default playing; cut to the screen's width */
        size_t fit = (size_t)((dst_w - LEFT - LEFT / 2) / CW - 13 - 4);
        snprintf(buf, size, "%s%s", sdl_audio_on_default() ? "N/A: " : "", output());
        if (fit >= 3 && fit < size && strlen(buf) > fit) {
            strcpy(buf + fit - 2, "..");
        }
    } else if (a == ROW_MODE) {
        static const char* const modes[] = { "SHARED", "EXCLUSIVE", "SHARED (exclusive refused)" };
        snprintf(buf, size, "%s", modes[sdl_audio_mode()]);
#ifdef CVS2_DC
    } else if (a == ROW_LANGUAGE) {
        /* and the one playing, when the setting starts the other at the next start */
        int now = arcade() ? english_set() : host_english;
        snprintf(buf, size, "%s%s", english_set() ? "ENGLISH" : "JAPANESE",
                 now == english_set() ? "" : now ? "  (NOW ENGLISH)" : "  (NOW JAPANESE)");
#endif
#ifdef CVS2_US
    } else if (a == ROW_DISC) {
        /* and the one playing, when the setting starts another at the next start */
        int now = arcade() ? naomi_rom_version() : NAOMI_AUTO;
        const char* want = disc() == NAOMI_AUTO ? "AUTO" : naomi_version_name(disc());
        if (now != NAOMI_AUTO && disc() != NAOMI_AUTO && disc() != now) {
            snprintf(buf, size, "%s  (NOW %s)", want, naomi_version_name(now));
        } else {
            snprintf(buf, size, "%s", want);
        }
#endif
    } else if (renderer_kind() != RENDERER_SOFT) {
        /* OpenGL: the resolution, not the aa */
        int i = gpu_picture(), w = 0, h = 0;
        int aa_off = renderer_kind() == RENDERER_GL && i >= 0 && strcmp(gpu_pictures[i].aa, "1") != 0;
#ifdef CVS2_SDL3
        view_drawn(&w, &h);
#endif
        snprintf(buf, size, "%s: %d by %d%s", i >= 0 ? gpu_pictures[i].name : "cvs2.cfg's", w, h,
                 aa_off ? "  (AA GPU ONLY)" : "");
    } else {
        snprintf(buf, size, "%s", picture());
    }
    for (i = 0; buf[i] != 0; i++) {
        buf[i] = buf[i] >= 'a' && buf[i] <= 'z' ? buf[i] - 'a' + 'A' : buf[i];
    }
    return buf;
}

static int open_, player, row, waiting;
static int nav_axis[2];     /* so a push moves once */

int menu_active(void) {
    return open_;
}

#ifdef CVS2_NETPLAY
void menu_open_join(const char* code) {
    open_ = 1, player = 0, row = ROW_NETPLAY, waiting = 0;
    netmenu_open_code(code);
}
#endif

/* a controller's buttons by their usual letters */
static const char* shown(const BINDING* b, char* buf, size_t size) {
    static const char* const buttons[SDL_GAMEPAD_BUTTON_COUNT] = {
        "A", "B", "X", "Y", "BACK", "GUIDE", "START", "L STICK", "R STICK", "LB", "RB",
        "D-UP", "D-DOWN", "D-LEFT", "D-RIGHT",
    };
    static const char* const axes[SDL_GAMEPAD_AXIS_COUNT][2] = {
        { "STICK LEFT", "STICK RIGHT" }, { "STICK UP", "STICK DOWN" },
        { "R STICK LEFT", "R STICK RIGHT" }, { "R STICK UP", "R STICK DOWN" }, { "LT", "LT" }, { "RT", "RT" },
    };
    if (b->type == BIND_KEY) {
        snprintf(buf, size, "%s", SDL_GetScancodeName(b->code));
    } else if (b->type == BIND_BUTTON && b->code < SDL_GAMEPAD_BUTTON_COUNT && buttons[b->code] != NULL) {
        snprintf(buf, size, "PAD %s", buttons[b->code]);
    } else if (b->type == BIND_AXIS && b->code < SDL_GAMEPAD_AXIS_COUNT) {
        snprintf(buf, size, "PAD %s", axes[b->code][b->dir > 0]);
    } else {
        binding_name(b, buf, size);
    }
    return buf;
}

void menu_draw(uint32_t* frame, int w, int h) {
    char line[200], one[60];
    SDL_Gamepad* pad = input_pad(player);
    int i, a, n;
    dst = frame, dst_w = w, dst_h = h;
#ifdef CVS2_NETPLAY
    if (netmenu_active()) {
        netmenu_draw(frame, w, h);
        return;
    }
#endif
    n = row_line(ROWS) + 1;     /* the last line, the help's second */
    line_h = TOP + n * CH + 7 * SCALE <= h ? CH : (h - TOP - 7 * SCALE) / n;
    for (i = 0; i < w * h; i++) {
        frame[i] = 0xFF000000u | ((frame[i] >> 2) & 0x3F3F3Fu);
    }
    snprintf(line, sizeof line, "CONTROLS     < PLAYER %d >", player + 1);
    draw_text(0, 0, line, WHITE);
    draw_text(0, 1, pad != NULL ? SDL_GetGamepadName(pad) : "NO CONTROLLER", GREY);
    for (a = 0; a < ROWS; a++) {
        uint32_t color = a == row ? YELLOW : WHITE;
        if (row_hidden(a)) {
            continue;
        }
        if (a == ROW_DEFAULTS) {
            draw_text(0, row_line(a), "SET TO DEFAULT", color);
            continue;
        }
        if (a == ROW_DONE || a == ROW_EXIT) {
            draw_text(0, row_line(a), a == ROW_DONE ? "DONE" : "EXIT THE GAME", color);
            continue;
        }
#ifdef CVS2_NETPLAY
        if (a == ROW_NETPLAY) {
            draw_text(0, row_line(a), "NETPLAY", color);
            continue;
        }
#endif
#ifdef CVS2_DC
        if (a == ROW_LANGUAGE) {
            draw_text(0, row_line(a), "DC LANGUAGE", color);
            snprintf(line, sizeof line, "< %s >", setting(a, one, sizeof one));
            draw_text(13, row_line(a), line, color);
            continue;
        }
#endif
#ifdef CVS2_US
        if (a == ROW_DISC) {
            draw_text(0, row_line(a), "ARCADE DISC", color);
            snprintf(line, sizeof line, "< %s >", setting(a, one, sizeof one));
            draw_text(13, row_line(a), line, color);
            continue;
        }
#endif
        if (a >= ROW_RENDERER && a <= ROW_MODE) {
            draw_text(0, row_line(a),
                      a == ROW_RENDERER ? "RENDERER" : a == ROW_PICTURE ? "PICTURE" : a == ROW_SPRITES ? "SPRITES"
                      : a == ROW_HUD ? "HUD" : a == ROW_SCALE ? "SCALE" : a == ROW_FULL ? "FULL SCREEN"
                      : a == ROW_SOUND ? "SOUND LIMIT" : a == ROW_OUTPUT ? "SOUND OUTPUT" : a == ROW_MODE ? "SOUND MODE"
                      : arcade() ? "FREE PLAY" : "UNLOCK", color);
            snprintf(line, sizeof line, "< %s >", setting(a, one, sizeof one));
            draw_text(13, row_line(a), line, color);
            continue;
        }
        draw_text(0, row_line(a), labels[a], color);
        if (waiting && a == row) {
            draw_text(13, row_line(a), "PRESS A KEY OR BUTTON (ESC: NO CHANGE)", YELLOW);
            continue;
        }
        n = 0;
        line[0] = 0;
        for (i = 0; i < MAX_BINDINGS && bindings[player][a][i].type != BIND_NONE; i++) {
            n += snprintf(line + n, sizeof line - n, "%s%s", i > 0 ? ", " : "",
                          shown(&bindings[player][a][i], one, sizeof one));
        }
        draw_text(13, row_line(a), n > 0 ? line : "-", color);
    }
    draw_text(0, row_line(ROWS), "UP/DOWN CHOOSE   LEFT/RIGHT PLAYER OR SETTING", GREY);
    draw_text(0, row_line(ROWS) + 1, "ENTER/A SET   DEL/X DEFAULT   ESC/B DONE", GREY);
}

static void close_menu(void) {
    open_ = 0;
    input_save(0);
    input_save(1);
}

static void take(const BINDING* b) {
    input_set(player, row, b);
    waiting = 0;
}

static void act(int up, int down, int left, int right, int enter, int reset, int back) {
    int a;
    if (up || down) {
        do {
            row = (row + (up ? ROWS - 1 : 1)) % ROWS;
        } while (row_hidden(row));
    } else if ((left || right) && row == ROW_PICTURE) {
        change_picture(right ? 1 : -1);
    } else if ((left || right || enter) && row == ROW_SPRITES) {
        change_sprites(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_HUD) {
        change_hud(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_SCALE) {
        change_scale(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_FULL) {
        fullscreen_set((fullscreen_kind() + (left ? 2 : 1)) % 3);     /* off, desktop, exclusive */
    } else if ((left || right || enter) && row == ROW_FREEPLAY) {
        change_freeplay();
    } else if ((left || right || enter) && row == ROW_SOUND) {
        change_sound();
    } else if ((left || right || enter) && row == ROW_OUTPUT) {
        change_output(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_MODE) {
        change_mode();
#ifdef CVS2_DC
    } else if ((left || right || enter) && row == ROW_LANGUAGE) {
        change_language();
#endif
#ifdef CVS2_US
    } else if ((left || right || enter) && row == ROW_DISC) {
        change_disc(left ? -1 : 1);
#endif
    } else if ((left || right || enter) && row == ROW_RENDERER) {
        change_renderer(left ? -1 : 1);
    } else if (enter && row == ROW_PICTURE) {
        change_picture(1);
    } else if (left || right) {
        player ^= 1;
    } else if (back) {
        close_menu();
    } else if (enter && row == ROW_DONE) {
        close_menu();
#ifdef CVS2_NETPLAY
    } else if (enter && row == ROW_NETPLAY) {
        netmenu_open();
#endif
    } else if (enter && row == ROW_EXIT) {
        SDL_Event quit = { SDL_EVENT_QUIT };
        close_menu();
        SDL_PushEvent(&quit);
    } else if (enter && row == ROW_DEFAULTS) {
        for (a = 0; a < ACTIONS; a++) {
            input_defaults(player, a);
        }
    } else if (enter) {
        waiting = 1;
    } else if (reset && row < ACTIONS) {
        input_defaults(player, row);
    }
}

/* 1 when it took the event */
int menu_event(const SDL_Event* e) {
    if (!open_) {
        int pl;
        if (e->type == SDL_EVENT_KEY_DOWN && key_scancode(e) == SDL_SCANCODE_F1 && !e->key.repeat) {
            open_ = 1, player = 0, row = 0, waiting = 0;
            return 1;
        }
        if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && (pl = input_pad_player(e->gbutton.which)) >= 0 &&
            input_menu_combo(pl)) {
            open_ = 1, player = pl, row = 0, waiting = 0;
            return 1;
        }
        return 0;
    }
#ifdef CVS2_NETPLAY
    if (netmenu_active()) {
        return netmenu_event(e);
    }
#endif
    if (waiting) {
        BINDING b = { BIND_NONE, 0, 0 };
        if (e->type == SDL_EVENT_KEY_DOWN && !e->key.repeat) {
            if (key_scancode(e) == SDL_SCANCODE_ESCAPE) {
                waiting = 0;
                return 1;
            }
            b.type = BIND_KEY, b.code = key_scancode(e);
        } else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
            b.type = BIND_BUTTON, b.code = e->gbutton.button;
        } else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && (e->gaxis.value > 24000 || e->gaxis.value < -24000)) {
            b.type = BIND_AXIS, b.code = e->gaxis.axis, b.dir = e->gaxis.value < 0 ? -1 : 1;
        }
        if (b.type != BIND_NONE) {
            take(&b);
        }
        return e->type != SDL_EVENT_QUIT;
    }
    if (e->type == SDL_EVENT_KEY_DOWN) {
        SDL_Scancode k = key_scancode(e);
        act(k == SDL_SCANCODE_UP, k == SDL_SCANCODE_DOWN, k == SDL_SCANCODE_LEFT, k == SDL_SCANCODE_RIGHT,
            (k == SDL_SCANCODE_RETURN || k == SDL_SCANCODE_KP_ENTER) && !e->key.repeat,
            k == SDL_SCANCODE_DELETE || k == SDL_SCANCODE_BACKSPACE,
            (k == SDL_SCANCODE_ESCAPE || k == SDL_SCANCODE_F1) && !e->key.repeat);
    } else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        int b = e->gbutton.button;
        act(b == SDL_GAMEPAD_BUTTON_DPAD_UP, b == SDL_GAMEPAD_BUTTON_DPAD_DOWN,
            b == SDL_GAMEPAD_BUTTON_DPAD_LEFT, b == SDL_GAMEPAD_BUTTON_DPAD_RIGHT, b == SDL_GAMEPAD_BUTTON_SOUTH,
            b == SDL_GAMEPAD_BUTTON_WEST, b == SDL_GAMEPAD_BUTTON_EAST);
    } else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION &&
               (e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX || e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY)) {
        int way = e->gaxis.value > 24000 ? 1 : e->gaxis.value < -24000 ? -1 : 0;
        int* last = &nav_axis[e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY];
        if (way != *last && way != 0) {
            int y = e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY;
            act(y && way < 0, y && way > 0, !y && way < 0, !y && way > 0, 0, 0, 0);
        }
        *last = way;
    }
    return e->type != SDL_EVENT_QUIT;
}

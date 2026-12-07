#include <pebble.h>
#include "words.h"

// ------------------------------------------------------------------ Einstellungen
#define SETTINGS_KEY 1
#define SETTINGS_VERSION 1

typedef struct {
  uint8_t version;
  uint8_t lang;
  uint8_t theme;
  bool show_date;
  bool show_dots;
} Settings;

static Settings s_settings;

// ------------------------------------------------------------------ Themes
typedef struct {
  uint8_t bg, fg, accent;   // GColor8-argb-Werte
} Theme;

#define C(x) (GColor##x##ARGB8)
static const Theme THEMES[] = {
  { C(Black),         C(White),     C(ChromeYellow) },  // 0 Classic
  { C(White),         C(Black),     C(DarkCandyAppleRed) }, // 1 Paper
  { C(OxfordBlue),    C(White),     C(VividCerulean) }, // 2 Ocean
  { C(DarkGreen),     C(White),     C(SpringBud) },     // 3 Forest
  { C(ImperialPurple),C(White),     C(Rajah) },         // 4 Dusk
  { C(White),         C(DarkGray),  C(JaegerGreen) },   // 5 Mint
  { C(Black),         C(LightGray), C(Orange) },        // 6 Ember
  { C(Black),         C(DarkGray),  C(White) },         // 7 Mono
};
#define THEME_COUNT ((int)ARRAY_LENGTH(THEMES))

static GColor col(uint8_t argb) { return (GColor){ .argb = argb }; }

// ------------------------------------------------------------------ Fonts
// Absteigende Größen; der Auto-Fit nimmt die größte, die passt.
#define FONT_STEPS 5
#if defined(PBL_PLATFORM_BASALT)
// Pebble Time / Time Steel: 144 x 168 px
static const uint32_t FONT_R_IDS[FONT_STEPS] = {
  RESOURCE_ID_FONT_R_28, RESOURCE_ID_FONT_R_24, RESOURCE_ID_FONT_R_22,
  RESOURCE_ID_FONT_R_20, RESOURCE_ID_FONT_R_18
};
static const uint32_t FONT_B_IDS[FONT_STEPS] = {
  RESOURCE_ID_FONT_B_28, RESOURCE_ID_FONT_B_24, RESOURCE_ID_FONT_B_22,
  RESOURCE_ID_FONT_B_20, RESOURCE_ID_FONT_B_18
};
#define FONT_DATE_ID RESOURCE_ID_FONT_R_14
#else
// Pebble Round 2 (260 x 260 px) und Pebble Time 2 (200 x 228 px)
static const uint32_t FONT_R_IDS[FONT_STEPS] = {
  RESOURCE_ID_FONT_R_44, RESOURCE_ID_FONT_R_38, RESOURCE_ID_FONT_R_32,
  RESOURCE_ID_FONT_R_28, RESOURCE_ID_FONT_R_24
};
static const uint32_t FONT_B_IDS[FONT_STEPS] = {
  RESOURCE_ID_FONT_B_44, RESOURCE_ID_FONT_B_38, RESOURCE_ID_FONT_B_32,
  RESOURCE_ID_FONT_B_28, RESOURCE_ID_FONT_B_24
};
#define FONT_DATE_ID RESOURCE_ID_FONT_R_20
#endif
static GFont s_font_r[FONT_STEPS];
static GFont s_font_b[FONT_STEPS];
static int16_t s_line_h[FONT_STEPS];
static GFont s_font_date;

// ------------------------------------------------------------------ Zustand
static Window *s_window;
static Layer *s_canvas;
static TimeText s_text;
static char s_date[32];
static int s_dots;

// ------------------------------------------------------------------ Hilfsfunktionen
#if defined(PBL_ROUND)
static int32_t isqrt(int32_t v) {
  if (v <= 0) return 0;
  int32_t x = v, y = (x + 1) / 2;
  while (y < x) { x = y; y = (x + v / x) / 2; }
  return x;
}
#endif

static int16_t text_width(const char *txt, GFont font) {
  GSize sz = graphics_text_layout_get_content_size(
      txt, font, GRect(0, 0, 1000, 200), GTextOverflowModeFill, GTextAlignmentLeft);
  return sz.w;
}

// Verfügbare Breite einer Zeile zwischen y0 und y1.
// Rund: Sehne des Kreises an der engsten Stelle der Zeile.
static int16_t usable_width(GRect b, int16_t y0, int16_t y1, int16_t pad) {
#if defined(PBL_ROUND)
  int16_t r = b.size.w / 2 - pad;
  int16_t cy = b.size.h / 2;
  int16_t d0 = abs(y0 - cy), d1 = abs(y1 - cy);
  int16_t dy = d0 > d1 ? d0 : d1;
  if (dy >= r) return 0;
  return 2 * isqrt((int32_t)r * r - (int32_t)dy * dy);
#else
  return b.size.w - 2 * pad;
#endif
}

// ------------------------------------------------------------------ Zeichnen
static void canvas_update(Layer *layer, GContext *ctx) {
  GRect b = layer_get_bounds(layer);
  const Theme *th = &THEMES[s_settings.theme % THEME_COUNT];

  graphics_context_set_fill_color(ctx, col(th->bg));
  graphics_fill_rect(ctx, b, 0, GCornerNone);

  const int16_t w = b.size.w, h = b.size.h;
  const int16_t pad = w / 26;   // 10 px auf 260 px

  // Bereich für den Text: oben Datum, unten Minutenpunkte
  int16_t top = h * 18 / 100;
  int16_t bottom = h * 82 / 100;
  if (!s_settings.show_date) top = h * 10 / 100;
  if (!s_settings.show_dots) bottom = h * 90 / 100;

  // Datum
  if (s_settings.show_date) {
    graphics_context_set_text_color(ctx, col(th->fg));
    graphics_draw_text(ctx, s_date, s_font_date,
                       GRect(0, h * 8 / 100, w, 30),
                       GTextOverflowModeTrailingEllipsis, GTextAlignmentCenter, NULL);
  }

  // Größte Schrift suchen, bei der jede Zeile in ihre Sehne passt
  int step = FONT_STEPS - 1;
  int16_t block_top = 0;
  for (int f = 0; f < FONT_STEPS; f++) {
    int16_t lh = s_line_h[f];
    int16_t total = lh * s_text.count;
    if (total > bottom - top) continue;

    int16_t y = top + (bottom - top - total) / 2;
    bool fits = true;
    for (int i = 0; i < s_text.count && fits; i++) {
      GFont font = s_text.lines[i].is_hour ? s_font_b[f] : s_font_r[f];
      int16_t y0 = y + i * lh;
      if (text_width(s_text.lines[i].text, font) > usable_width(b, y0, y0 + lh, pad)) {
        fits = false;
      }
    }
    if (fits) { step = f; block_top = y; break; }
  }
  if (block_top == 0) {
    block_top = top + (bottom - top - s_line_h[step] * s_text.count) / 2;
  }

  // Zeilen zeichnen. Pebble setzt Glyphen etwas unterhalb der Rect-Oberkante,
  // deshalb ein kleiner Versatz nach oben.
  int16_t lh = s_line_h[step];
  int16_t nudge = lh / 7;
  for (int i = 0; i < s_text.count; i++) {
    TextLine *ln = &s_text.lines[i];
    graphics_context_set_text_color(ctx, col(ln->is_hour ? th->accent : th->fg));
    graphics_draw_text(ctx, ln->text, ln->is_hour ? s_font_b[step] : s_font_r[step],
                       GRect(0, block_top + i * lh - nudge, w, lh + nudge * 2),
                       GTextOverflowModeFill, GTextAlignmentCenter, NULL);
  }

  // Minutenpunkte
  if (s_settings.show_dots && s_dots > 0) {
    const int16_t r = w / 65 + 1;           // 5 px auf 260 px
    const int16_t gap = r * 3;
    int16_t total = s_dots * 2 * r + (s_dots - 1) * (gap - 2 * r);
    int16_t x = (w - total) / 2 + r;
    int16_t y = h * 88 / 100;
    graphics_context_set_fill_color(ctx, col(th->accent));
    for (int i = 0; i < s_dots; i++) {
      graphics_fill_circle(ctx, GPoint(x + i * gap, y), r);
    }
  }
}

// ------------------------------------------------------------------ Zeit
static void update_time(void) {
  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  words_time((Lang)s_settings.lang, t->tm_hour, t->tm_min, &s_text);
  words_date((Lang)s_settings.lang, t, s_date, sizeof(s_date));
  s_dots = t->tm_min % 5;
  layer_mark_dirty(s_canvas);
}

static void tick_handler(struct tm *t, TimeUnits changed) {
  update_time();
}

// ------------------------------------------------------------------ Einstellungen laden/speichern
static void settings_defaults(void) {
  s_settings = (Settings){
    .version = SETTINGS_VERSION,
    .lang = words_lang_from_locale(i18n_get_system_locale()),
    .theme = 0,
    .show_date = true,
    .show_dots = true,
  };
}

static void settings_load(void) {
  settings_defaults();
  if (persist_exists(SETTINGS_KEY)) {
    Settings tmp;
    persist_read_data(SETTINGS_KEY, &tmp, sizeof(tmp));
    if (tmp.version == SETTINGS_VERSION) s_settings = tmp;
  }
}

static void settings_save(void) {
  persist_write_data(SETTINGS_KEY, &s_settings, sizeof(s_settings));
}

// Clay sendet Selects als String, Toggles als Zahl
static int tuple_int(Tuple *t) {
  if (t->type == TUPLE_CSTRING) return atoi(t->value->cstring);
  return t->value->int32;
}

static void inbox_received(DictionaryIterator *iter, void *context) {
  Tuple *t;
  if ((t = dict_find(iter, MESSAGE_KEY_LANGUAGE)))  s_settings.lang = tuple_int(t) % LANG_COUNT;
  if ((t = dict_find(iter, MESSAGE_KEY_THEME)))     s_settings.theme = tuple_int(t) % THEME_COUNT;
  if ((t = dict_find(iter, MESSAGE_KEY_SHOW_DATE))) s_settings.show_date = tuple_int(t) != 0;
  if ((t = dict_find(iter, MESSAGE_KEY_SHOW_DOTS))) s_settings.show_dots = tuple_int(t) != 0;
  settings_save();
  update_time();
}

// ------------------------------------------------------------------ Lebenszyklus
static void fonts_load(void) {
  for (int f = 0; f < FONT_STEPS; f++) {
    s_font_r[f] = fonts_load_custom_font(resource_get_handle(FONT_R_IDS[f]));
    s_font_b[f] = fonts_load_custom_font(resource_get_handle(FONT_B_IDS[f]));
    GSize sz = graphics_text_layout_get_content_size(
        "Ég", s_font_r[f], GRect(0, 0, 1000, 200),
        GTextOverflowModeFill, GTextAlignmentLeft);
    s_line_h[f] = sz.h;
  }
  s_font_date = fonts_load_custom_font(resource_get_handle(FONT_DATE_ID));
}

static void fonts_unload(void) {
  for (int f = 0; f < FONT_STEPS; f++) {
    fonts_unload_custom_font(s_font_r[f]);
    fonts_unload_custom_font(s_font_b[f]);
  }
  fonts_unload_custom_font(s_font_date);
}

static void window_load(Window *window) {
  Layer *root = window_get_root_layer(window);
  s_canvas = layer_create(layer_get_bounds(root));
  layer_set_update_proc(s_canvas, canvas_update);
  layer_add_child(root, s_canvas);
}

static void window_unload(Window *window) {
  layer_destroy(s_canvas);
}

static void init(void) {
  settings_load();
  fonts_load();

  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers){
    .load = window_load,
    .unload = window_unload,
  });
  window_stack_push(s_window, true);

  update_time();
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);

  app_message_register_inbox_received(inbox_received);
  app_message_open(256, 64);

  APP_LOG(APP_LOG_LEVEL_INFO, "heap free after init: %d", (int)heap_bytes_free());
}

static void deinit(void) {
  tick_timer_service_unsubscribe();
  window_destroy(s_window);
  fonts_unload();
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}

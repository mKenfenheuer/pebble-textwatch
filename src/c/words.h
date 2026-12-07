#pragma once
#include <pebble.h>

#define MAX_LINES 4
#define LINE_LEN 32

typedef enum {
  LANG_DE = 0,
  LANG_EN,
  LANG_NL,
  LANG_FR,
  LANG_ES,
  LANG_IT,
  LANG_COUNT
} Lang;

typedef struct {
  char text[LINE_LEN];
  bool is_hour;   // Zeile enthält die Stunde -> Akzentfarbe, fette Schrift
} TextLine;

typedef struct {
  TextLine lines[MAX_LINES];
  int count;
} TimeText;

// Baut die Zeit in Worten. Minuten werden auf 5 abgerundet,
// der Rest erscheint als Minutenpunkte.
void words_time(Lang lang, int hour24, int minute, TimeText *out);

// Kurzes Datum in der gewählten Sprache, z. B. "Sa, 3. Okt".
void words_date(Lang lang, const struct tm *t, char *buf, size_t len);

// Leitet die Standardsprache aus der Systemsprache des Telefons ab.
Lang words_lang_from_locale(const char *locale);

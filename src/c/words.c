#include "words.h"

// Eine Vorlage pro Fünf-Minuten-Schritt (0, 5, ..., 55).
// "%H" = Stundenwort, "%U" = französisch "Heure(s)" (entfällt bei Midi/Minuit).
// next = true: Die Vorlage bezieht sich auf die folgende Stunde ("Viertel vor Acht").
typedef struct {
  const char *l[MAX_LINES];
  bool next;
} Tmpl;

// ---------------------------------------------------------------- Deutsch
static const char *DE_H[12] = {
  "Zwölf", "Eins", "Zwei", "Drei", "Vier", "Fünf",
  "Sechs", "Sieben", "Acht", "Neun", "Zehn", "Elf"
};
static const Tmpl DE_T[12] = {
  {{"%H", "Uhr"}, false},
  {{"Fünf", "Nach", "%H"}, false},
  {{"Zehn", "Nach", "%H"}, false},
  {{"Viertel", "Nach", "%H"}, false},
  {{"Zwanzig", "Nach", "%H"}, false},
  {{"Fünf", "Vor", "Halb", "%H"}, true},
  {{"Halb", "%H"}, true},
  {{"Fünf", "Nach", "Halb", "%H"}, true},
  {{"Zwanzig", "Vor", "%H"}, true},
  {{"Viertel", "Vor", "%H"}, true},
  {{"Zehn", "Vor", "%H"}, true},
  {{"Fünf", "Vor", "%H"}, true},
};

// ---------------------------------------------------------------- English
static const char *EN_H[12] = {
  "Twelve", "One", "Two", "Three", "Four", "Five",
  "Six", "Seven", "Eight", "Nine", "Ten", "Eleven"
};
static const Tmpl EN_T[12] = {
  {{"%H", "O'Clock"}, false},
  {{"Five", "Past", "%H"}, false},
  {{"Ten", "Past", "%H"}, false},
  {{"Quarter", "Past", "%H"}, false},
  {{"Twenty", "Past", "%H"}, false},
  {{"Twenty", "Five", "Past", "%H"}, false},
  {{"Half", "Past", "%H"}, false},
  {{"Twenty", "Five", "To", "%H"}, true},
  {{"Twenty", "To", "%H"}, true},
  {{"Quarter", "To", "%H"}, true},
  {{"Ten", "To", "%H"}, true},
  {{"Five", "To", "%H"}, true},
};

// ---------------------------------------------------------------- Nederlands
static const char *NL_H[12] = {
  "Twaalf", "Eén", "Twee", "Drie", "Vier", "Vijf",
  "Zes", "Zeven", "Acht", "Negen", "Tien", "Elf"
};
static const Tmpl NL_T[12] = {
  {{"%H", "Uur"}, false},
  {{"Vijf", "Over", "%H"}, false},
  {{"Tien", "Over", "%H"}, false},
  {{"Kwart", "Over", "%H"}, false},
  {{"Tien", "Voor", "Half", "%H"}, true},
  {{"Vijf", "Voor", "Half", "%H"}, true},
  {{"Half", "%H"}, true},
  {{"Vijf", "Over", "Half", "%H"}, true},
  {{"Tien", "Over", "Half", "%H"}, true},
  {{"Kwart", "Voor", "%H"}, true},
  {{"Tien", "Voor", "%H"}, true},
  {{"Vijf", "Voor", "%H"}, true},
};

// ---------------------------------------------------------------- Français
static const char *FR_H[12] = {
  "Douze", "Une", "Deux", "Trois", "Quatre", "Cinq",
  "Six", "Sept", "Huit", "Neuf", "Dix", "Onze"
};
static const Tmpl FR_T[12] = {
  {{"%H", "%U"}, false},
  {{"%H", "%U", "Cinq"}, false},
  {{"%H", "%U", "Dix"}, false},
  {{"%H", "%U", "Et Quart"}, false},
  {{"%H", "%U", "Vingt"}, false},
  {{"%H", "%U", "Vingt-Cinq"}, false},
  {{"%H", "%U", "Et Demie"}, false},
  {{"%H", "%U", "Moins", "Vingt-Cinq"}, true},
  {{"%H", "%U", "Moins Vingt"}, true},
  {{"%H", "%U", "Moins", "Le Quart"}, true},
  {{"%H", "%U", "Moins Dix"}, true},
  {{"%H", "%U", "Moins Cinq"}, true},
};

// ---------------------------------------------------------------- Español
static const char *ES_H[12] = {
  "Las Doce", "La Una", "Las Dos", "Las Tres", "Las Cuatro", "Las Cinco",
  "Las Seis", "Las Siete", "Las Ocho", "Las Nueve", "Las Diez", "Las Once"
};
static const Tmpl ES_T[12] = {
  {{"%H", "En Punto"}, false},
  {{"%H", "Y", "Cinco"}, false},
  {{"%H", "Y", "Diez"}, false},
  {{"%H", "Y", "Cuarto"}, false},
  {{"%H", "Y", "Veinte"}, false},
  {{"%H", "Y", "Veinticinco"}, false},
  {{"%H", "Y", "Media"}, false},
  {{"%H", "Menos", "Veinticinco"}, true},
  {{"%H", "Menos", "Veinte"}, true},
  {{"%H", "Menos", "Cuarto"}, true},
  {{"%H", "Menos", "Diez"}, true},
  {{"%H", "Menos", "Cinco"}, true},
};

// ---------------------------------------------------------------- Italiano
static const char *IT_H[12] = {
  "Le Dodici", "L'Una", "Le Due", "Le Tre", "Le Quattro", "Le Cinque",
  "Le Sei", "Le Sette", "Le Otto", "Le Nove", "Le Dieci", "Le Undici"
};
static const Tmpl IT_T[12] = {
  {{"%H", "In Punto"}, false},
  {{"%H", "E", "Cinque"}, false},
  {{"%H", "E", "Dieci"}, false},
  {{"%H", "E Un", "Quarto"}, false},
  {{"%H", "E", "Venti"}, false},
  {{"%H", "E", "Venticinque"}, false},
  {{"%H", "E", "Mezza"}, false},
  {{"%H", "Meno", "Venticinque"}, true},
  {{"%H", "Meno", "Venti"}, true},
  {{"%H", "Meno Un", "Quarto"}, true},
  {{"%H", "Meno", "Dieci"}, true},
  {{"%H", "Meno", "Cinque"}, true},
};

static const Tmpl *TEMPLATES[LANG_COUNT] = { DE_T, EN_T, NL_T, FR_T, ES_T, IT_T };
static const char **HOURS[LANG_COUNT]    = { DE_H, EN_H, NL_H, FR_H, ES_H, IT_H };

static const char *hour_word(Lang lang, int h24, int step) {
  int h12 = h24 % 12;
  if (lang == LANG_DE && h12 == 1 && step == 0) {
    return "Ein";                      // "Ein Uhr" statt "Eins Uhr"
  }
  if (lang == LANG_FR && h12 == 0) {
    return (h24 == 12) ? "Midi" : "Minuit";
  }
  return HOURS[lang][h12];
}

static const char *fr_unit(int h24) {
  int h12 = h24 % 12;
  if (h12 == 0) return NULL;           // "Midi et Demie" ohne "Heures"
  return (h12 == 1) ? "Heure" : "Heures";
}

void words_time(Lang lang, int hour24, int minute, TimeText *out) {
  if ((unsigned)lang >= LANG_COUNT) lang = LANG_EN;

  int step = minute / 5;
  const Tmpl *t = &TEMPLATES[lang][step];
  int h = t->next ? (hour24 + 1) % 24 : hour24;

  out->count = 0;
  for (int i = 0; i < MAX_LINES && t->l[i]; i++) {
    const char *src = t->l[i];
    bool is_hour = false;

    if (strcmp(src, "%H") == 0) {
      src = hour_word(lang, h, step);
      is_hour = true;
    } else if (strcmp(src, "%U") == 0) {
      src = fr_unit(h);
      if (!src) continue;
    }

    TextLine *line = &out->lines[out->count++];
    strncpy(line->text, src, LINE_LEN - 1);
    line->text[LINE_LEN - 1] = '\0';
    line->is_hour = is_hour;
  }
}

// ---------------------------------------------------------------- Datum
static const char *WDAY[LANG_COUNT][7] = {
  {"So", "Mo", "Di", "Mi", "Do", "Fr", "Sa"},
  {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"},
  {"Zo", "Ma", "Di", "Wo", "Do", "Vr", "Za"},
  {"Dim", "Lun", "Mar", "Mer", "Jeu", "Ven", "Sam"},
  {"Dom", "Lun", "Mar", "Mié", "Jue", "Vie", "Sáb"},
  {"Dom", "Lun", "Mar", "Mer", "Gio", "Ven", "Sab"},
};

static const char *MON[LANG_COUNT][12] = {
  {"Jan", "Feb", "Mär", "Apr", "Mai", "Jun", "Jul", "Aug", "Sep", "Okt", "Nov", "Dez"},
  {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"},
  {"Jan", "Feb", "Mrt", "Apr", "Mei", "Jun", "Jul", "Aug", "Sep", "Okt", "Nov", "Dec"},
  {"Janv", "Févr", "Mars", "Avr", "Mai", "Juin", "Juil", "Août", "Sept", "Oct", "Nov", "Déc"},
  {"Ene", "Feb", "Mar", "Abr", "May", "Jun", "Jul", "Ago", "Sep", "Oct", "Nov", "Dic"},
  {"Gen", "Feb", "Mar", "Apr", "Mag", "Giu", "Lug", "Ago", "Set", "Ott", "Nov", "Dic"},
};

void words_date(Lang lang, const struct tm *t, char *buf, size_t len) {
  if ((unsigned)lang >= LANG_COUNT) lang = LANG_EN;
  const char *wd = WDAY[lang][t->tm_wday];
  const char *mo = MON[lang][t->tm_mon];

  if (lang == LANG_DE) {
    snprintf(buf, len, "%s, %d. %s", wd, t->tm_mday, mo);
  } else {
    snprintf(buf, len, "%s %d %s", wd, t->tm_mday, mo);
  }
}

Lang words_lang_from_locale(const char *locale) {
  if (!locale) return LANG_EN;
  if (strncmp(locale, "de", 2) == 0) return LANG_DE;
  if (strncmp(locale, "nl", 2) == 0) return LANG_NL;
  if (strncmp(locale, "fr", 2) == 0) return LANG_FR;
  if (strncmp(locale, "es", 2) == 0) return LANG_ES;
  if (strncmp(locale, "it", 2) == 0) return LANG_IT;
  return LANG_EN;
}

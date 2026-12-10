module.exports = [
  { "type": "heading", "defaultValue": "Text Watch" },
  { "type": "text", "defaultValue": "Time in words, in six languages." },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": "Language" },
      {
        "type": "select",
        "messageKey": "LANGUAGE",
        "label": "Language",
        "defaultValue": "0",
        "options": [
          { "label": "Deutsch",    "value": "0" },
          { "label": "English",    "value": "1" },
          { "label": "Nederlands", "value": "2" },
          { "label": "Français",   "value": "3" },
          { "label": "Español",    "value": "4" },
          { "label": "Italiano",   "value": "5" }
        ]
      }
    ]
  },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": "Colours" },
      {
        "type": "select",
        "messageKey": "THEME",
        "label": "Colour theme",
        "defaultValue": "0",
        "options": [
          { "label": "Classic", "value": "0" },
          { "label": "Paper",   "value": "1" },
          { "label": "Ocean",   "value": "2" },
          { "label": "Forest",  "value": "3" },
          { "label": "Dusk",    "value": "4" },
          { "label": "Mint",    "value": "5" },
          { "label": "Ember",   "value": "6" },
          { "label": "Mono",    "value": "7" },
          { "label": "Custom",  "value": "8" }
        ]
      },
      { "type": "color", "messageKey": "CUSTOM_BG",     "label": "Background", "defaultValue": "000000", "sunlight": false },
      { "type": "color", "messageKey": "CUSTOM_FG",     "label": "Text",       "defaultValue": "FFFFFF", "sunlight": false },
      { "type": "color", "messageKey": "CUSTOM_ACCENT", "label": "Hour and minute dots", "defaultValue": "FFAA00", "sunlight": false },
      {
        "type": "toggle",
        "messageKey": "HIGH_CONTRAST",
        "label": "Maximum contrast",
        "description": "Pure black and white, every line in bold. Overrides the colour theme.",
        "defaultValue": false
      }
    ]
  },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": "Text" },
      {
        "type": "select",
        "messageKey": "FONT",
        "label": "Font",
        "defaultValue": "0",
        "options": [
          { "label": "Serif",     "value": "0" },
          { "label": "Sans",      "value": "1" },
          { "label": "Condensed", "value": "2" }
        ]
      },
      {
        "type": "select",
        "messageKey": "FONT_SIZE",
        "label": "Text size",
        "description": "Long phrases shrink further when they do not fit.",
        "defaultValue": "0",
        "options": [
          { "label": "Large",  "value": "0" },
          { "label": "Medium", "value": "1" },
          { "label": "Small",  "value": "2" }
        ]
      },
      { "type": "toggle", "messageKey": "SHOW_DATE", "label": "Show date",   "defaultValue": true },
      { "type": "toggle", "messageKey": "SHOW_DOTS", "label": "Minute dots", "defaultValue": true }
    ]
  },
  { "type": "submit", "defaultValue": "Save" }
];

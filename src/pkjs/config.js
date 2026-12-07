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
      { "type": "heading", "defaultValue": "Appearance" },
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
          { "label": "Mono",    "value": "7" }
        ]
      },
      { "type": "toggle", "messageKey": "SHOW_DATE", "label": "Show date",   "defaultValue": true },
      { "type": "toggle", "messageKey": "SHOW_DOTS", "label": "Minute dots", "defaultValue": true }
    ]
  },
  { "type": "submit", "defaultValue": "Save" }
];

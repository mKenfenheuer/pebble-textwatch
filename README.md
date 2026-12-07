# Text Watch for Pebble

[![Build](https://github.com/mKenfenheuer/pebble-textwatch/actions/workflows/build.yml/badge.svg)](https://github.com/mKenfenheuer/pebble-textwatch/actions/workflows/build.yml)

A Pebble watch face that tells the time in words, the way you say it:
"Fünf vor halb zwei" instead of 13:25. It is the Pebble version of
[Text Watch – Time in Words](https://play.google.com/store/apps/details?id=it.ksol.textwatch) for Wear OS.

![Banner](store/banners/gabbro_banner.png)

## Features

- Six languages: Deutsch, English, Nederlands, Français, Español, Italiano.
  The face starts in the phone language; the settings page on the phone changes it.
- Up to four lines of text. Each layout picks the largest font that fits,
  and on round screens every line fits the width of the circle at its height.
- Minute dots: up to four dots count the minutes between the five-minute steps.
- The date in the language of the watch face.
- Eight colour themes; the hour appears in bold in the accent colour.
- Date and minute dots can be turned off.

## Supported watches

| Platform | Watch | Display | Font sizes |
|---|---|---|---|
| gabbro | Pebble Round 2 | 260 × 260, round | 44–24 px |
| emery | Pebble Time 2 | 200 × 228 | 44–24 px |
| basalt | Pebble Time, Pebble Time Steel | 144 × 168 | 28–18 px |

## Screenshots

| | Pebble Round 2 | Pebble Time 2 | Pebble Time |
|---|---|---|---|
| Deutsch | ![](store/screenshots/gabbro_1.png) | ![](store/screenshots/emery_1.png) | ![](store/screenshots/basalt_1.png) |
| English | ![](store/screenshots/gabbro_2.png) | ![](store/screenshots/emery_2.png) | ![](store/screenshots/basalt_2.png) |
| Français | ![](store/screenshots/gabbro_3.png) | ![](store/screenshots/emery_3.png) | ![](store/screenshots/basalt_3.png) |
| Español | ![](store/screenshots/gabbro_4.png) | ![](store/screenshots/emery_4.png) | ![](store/screenshots/basalt_4.png) |
| Italiano | ![](store/screenshots/gabbro_5.png) | ![](store/screenshots/emery_5.png) | ![](store/screenshots/basalt_5.png) |

## Build and install

Requires the Pebble SDK (`pebble` tool 5.x).

```sh
pebble build
pebble install --emulator gabbro      # or emery, basalt
pebble install --phone <phone IP>     # real watch, Developer Connection enabled
```

## Continuous build

`.github/workflows/build.yml` builds the `.pbw` with Pebble SDK 4.44 on every push
to `main` and on every pull request, and stores it as a workflow artifact
(`textwatch-<version>.pbw`). A tag such as `v1.0.0` also creates a GitHub release
with the `.pbw` attached:

```sh
git tag v1.0.0 && git push origin v1.0.0
```

## Project structure

| Path | Content |
|---|---|
| `src/c/words.c` | Language tables: one phrase template per five-minute step, hour words, weekday and month names |
| `src/c/main.c` | Layout, font auto-fit, themes, settings, AppMessage |
| `src/pkjs/` | Settings page on the phone ([@rebble/clay](https://www.npmjs.com/package/@rebble/clay)) |
| `resources/fonts/` | Noto Serif; `package.json` assigns the font sizes to each platform via `targetPlatforms` |
| `store/` | Appstore screenshots, banners and listing text |
| `tools/` | Scripts that regenerate the screenshots and banners |

## Adding a language

1. Add a value to the `Lang` enum in `src/c/words.h`.
2. Add twelve hour words and twelve phrase templates in `src/c/words.c`. A template marks
   the hour with `%H` and sets `next = true` when it refers to the following hour
   ("Viertel vor **Acht**" at 7:45).
3. Add weekday and month abbreviations.
4. Add the language to `src/pkjs/config.js`.
5. Add any new accented characters to `characterRegex` in `package.json`.
   The fonts only contain the glyphs listed there.

## Store assets

```sh
tools/shots.sh gabbro      # five screenshots per platform, unframed, exact display size
python3 tools/banner.py    # 720 × 320 banner per platform
```

## Preview image in the Pebble app

For sideloaded installs the Pebble app shows the image that `pebble.images.screenshot`
in `package.json` points to. The SDK copies the field into `appinfo.json`.
The app only accepts http(s) URLs, so the field points to a screenshot in this
repository. Store installs show the listing screenshots instead.

## Licences

The code of this watch face is licensed under the MIT License, see [`LICENSE`](LICENSE).

Noto Serif is licensed under the SIL Open Font License 1.1, see
[`resources/fonts/OFL.txt`](resources/fonts/OFL.txt). The OFL applies to the font
files only, not to the rest of the repository.

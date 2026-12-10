# Writes the font resources into package.json.
# Usage (from the repository root): python3 tools/gen_resources.py
#
# Every family gets five sizes in regular and bold per platform group,
# plus one regular size for the date. src/c/main.c expects exactly these names:
# FONT_<FAMILY>_<R|B>_<size>.
import json
import os

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")

FAMILIES = {
    "SERIF": ("NotoSerif-Regular.ttf", "NotoSerif-Bold.ttf"),
    "SANS": ("NotoSans-Regular.ttf", "NotoSans-Bold.ttf"),
    "COND": ("NotoSans-Condensed.ttf", "NotoSans-CondensedBold.ttf"),
}

# platform group -> (line sizes, largest first; date size)
GROUPS = {
    ("gabbro", "emery"): ([44, 38, 32, 28, 24], 20),
    ("basalt",): ([28, 24, 22, 20, 18], 14),
}

# Only the glyphs the language tables in src/c/words.c use.
CHARSET = "[ ',.0-9A-Za-z\\-áäçéñöûü]"

def main():
    path = os.path.join(ROOT, "package.json")
    with open(path, encoding="utf-8") as f:
        pkg = json.load(f)

    wanted = {}   # (name, file) -> set of platforms
    for platforms, (sizes, date_size) in GROUPS.items():
        for fam, (regular, bold) in FAMILIES.items():
            for size in sizes + [date_size]:
                wanted.setdefault((f"FONT_{fam}_R_{size}", regular), set()).update(platforms)
            for size in sizes:
                wanted.setdefault((f"FONT_{fam}_B_{size}", bold), set()).update(platforms)

    media = []
    for (name, file), platforms in sorted(wanted.items()):
        media.append({
            "type": "font",
            "name": name,
            "file": f"fonts/{file}",
            "characterRegex": CHARSET,
            "targetPlatforms": sorted(platforms),
        })
    pkg["pebble"]["resources"]["media"] = media

    with open(path, "w", encoding="utf-8") as f:
        json.dump(pkg, f, indent=2, ensure_ascii=False)
        f.write("\n")
    print(f"{len(media)} font resources written")

if __name__ == "__main__":
    main()

"""UI test for the Text Watch settings page (Clay) with Playwright.

Opens the page the phone would show, checks which controls appear for each
theme and contrast setting, saves, and checks the values the watch receives.
Usage: python3 tools/test/test_clay.py <file with data: URL> <screenshot dir>
"""
import json
import sys
import urllib.parse

from playwright.sync_api import sync_playwright

url = open(sys.argv[1]).read()
# The page sets window.returnTo to pebblejs://close#, which a browser cannot open.
# Point it at a test address that the route below captures.
html = urllib.parse.unquote(url.split(",", 1)[1])
assert 'window.returnTo="pebblejs://close#"' in html
html = html.replace('window.returnTo="pebblejs://close#"', 'window.returnTo="https://clay.test/close#"')
url = "data:text/html;charset=utf-8," + urllib.parse.quote(html)
out = sys.argv[2]
captured = {}
failures = []


def check(cond, msg):
    print(("PASS " if cond else "FAIL ") + msg)
    if not cond:
        failures.append(msg)


LABELS = {
    "LANGUAGE": "Language", "THEME": "Colour theme", "CUSTOM_BG": "Background",
    "CUSTOM_FG": "Text", "CUSTOM_ACCENT": "Hour and minute dots",
    "HIGH_CONTRAST": "Maximum contrast", "FONT": "Font", "FONT_SIZE": "Text size",
}


def comp(page, key):
    # Clay gives inputs no names; each item is a .component with a span.label
    label = page.locator("span.label").filter(has_text=__import__("re").compile("^" + LABELS[key] + "$"))
    return page.locator(".component").filter(has=label).first


def visible(page, key):
    c = comp(page, key)
    return c.is_visible() if c.count() else None


with sync_playwright() as p:
    browser = p.chromium.launch()
    page = browser.new_page(viewport={"width": 390, "height": 844}, device_scale_factor=2)

    def on_route(route):
        captured["url"] = route.request.url
        route.fulfill(status=200, body="ok")

    page.route("https://clay.test/**", on_route)
    page.goto(url)
    page.wait_for_selector("text=Text Watch")

    theme = comp(page, "THEME").locator("select")
    contrast = comp(page, "HIGH_CONTRAST").locator("label")
    check(theme.count() == 1 and contrast.count() == 1, "theme select and contrast toggle exist")

    # 1. Default theme: no colour pickers
    check(visible(page, "CUSTOM_BG") is False, "colour pickers hidden for a preset theme")
    page.screenshot(path=f"{out}/clay_1_default.png", full_page=True)

    # 2. Custom theme: pickers appear
    theme.select_option("8")
    page.wait_for_timeout(300)
    check(all(visible(page, k) for k in ["CUSTOM_BG", "CUSTOM_FG", "CUSTOM_ACCENT"]),
          "all three colour pickers visible for Custom")
    page.screenshot(path=f"{out}/clay_2_custom.png", full_page=True)

    # 3. Maximum contrast: theme and pickers hidden
    contrast.click()
    page.wait_for_timeout(300)
    check(visible(page, "THEME") is False, "theme select hidden with maximum contrast")
    check(visible(page, "CUSTOM_BG") is False, "colour pickers hidden with maximum contrast")
    page.screenshot(path=f"{out}/clay_3_contrast.png", full_page=True)

    # 4. Contrast off again: Custom pickers return
    contrast.click()
    page.wait_for_timeout(300)
    check(visible(page, "THEME") is True and visible(page, "CUSTOM_BG") is True,
          "theme and pickers return when contrast is off")

    # 5. Text settings, then save
    comp(page, "FONT").locator("select").select_option("2")
    comp(page, "FONT_SIZE").locator("select").select_option("1")
    comp(page, "LANGUAGE").locator("select").select_option("0")
    page.screenshot(path=f"{out}/clay_4_text.png", full_page=True)
    page.locator("button[type=submit]").click()
    page.wait_for_url("https://clay.test/**", timeout=5000)
    captured["url"] = page.url   # the route sees no fragment, the page URL does
    browser.close()

check("url" in captured, "Save returns the settings")
if "url" in captured:
    payload = json.loads(urllib.parse.unquote(captured["url"].split("#", 1)[1]))
    values = {k: (v.get("value") if isinstance(v, dict) else v) for k, v in payload.items()}
    print(json.dumps(values, indent=1))
    check(str(values.get("THEME")) == "8", "THEME = 8 (Custom)")
    check(str(values.get("FONT")) == "2", "FONT = 2 (Condensed)")
    check(str(values.get("FONT_SIZE")) == "1", "FONT_SIZE = 1 (Medium)")
    check(values.get("HIGH_CONTRAST") in (False, 0), "HIGH_CONTRAST off")
    check(isinstance(values.get("CUSTOM_BG"), int), "CUSTOM_BG sent as a number")

print(f"\n{len(failures)} failure(s)")
sys.exit(1 if failures else 0)

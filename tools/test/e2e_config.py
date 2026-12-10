"""End-to-end settings test: Playwright on the settings page, result to the emulator.

pebble emu-app-config writes an HTML file that redirects to a hosted Clay helper,
with return_to pointing at the emulator's phone part (pypkjs). This script takes
the settings page out of that file, points its return address at pypkjs and
drives it in Chromium. pypkjs then sends the values to the watch as on a phone.
Usage: python3 tools/test/e2e_config.py <html written by emu-app-config> <screenshot path> [actions JSON]
actions: [["Label", "select", "value"], ["Label", "toggle"]]; defaults to German,
Condensed, maximum contrast.
"""
import json
import html as html_lib
import re
import sys
import urllib.parse

from playwright.sync_api import sync_playwright

src = open(sys.argv[1]).read()
# The URL sits in an HTML attribute, so pypkjs escapes it (' becomes &#x27;).
target = html_lib.unescape(re.search(r'URL=([^"]+)"', src).group(1))
query, page_html = target.split("#", 1)
return_to = urllib.parse.parse_qs(urllib.parse.urlsplit(query).query)["return_to"][0]
html = urllib.parse.unquote(page_html)
# The hosted helper normally fills in this placeholder.
assert 'window.returnTo="$$RETURN_TO$$"' in html
html = html.replace('window.returnTo="$$RETURN_TO$$"', f'window.returnTo="{return_to}"')
print("return_to:", return_to)


def comp(page, label):
    lab = page.locator("span.label").filter(has_text=re.compile("^" + label + "$"))
    return page.locator(".component").filter(has=lab).first


with sync_playwright() as p:
    browser = p.chromium.launch()
    page = browser.new_page(viewport={"width": 390, "height": 844})
    page.goto("data:text/html;charset=utf-8," + urllib.parse.quote(html))
    page.wait_for_selector("text=Text Watch")
    actions = json.loads(sys.argv[3]) if len(sys.argv) > 3 else [
        ["Language", "select", "0"], ["Font", "select", "2"], ["Maximum contrast", "toggle"]]
    for label, kind, *value in actions:
        if kind == "select":
            comp(page, label).locator("select").select_option(value[0])
        else:
            comp(page, label).locator("label").click()
    page.screenshot(path=sys.argv[2], full_page=True)
    with page.expect_navigation(timeout=10000):
        page.locator("button[type=submit]").click()
    print("returned to:", page.url[:60], "| body:", page.inner_text("body")[:80])
    browser.close()

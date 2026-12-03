# Generates the three logo concepts (lime on black) with the FLEX / CIV / BCD suffixes
# and a preview page. Run: python design/logo/make_logos.py
import os

LIME = "#32cd32"
OUT = os.path.dirname(os.path.abspath(__file__))
SUFFIXES = ["FLEX", "CIV", "BCD"]
WORD = 'font-family="Arial Black,Arial,sans-serif" font-weight="900"'


def frame(body):
    return ('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 400 100" width="400" height="100">'
            '<rect width="400" height="100" fill="#000"/>' + body + "</svg>")


def honeycomb(suffix):
    return frame(
        f'<path d="M50 8 86 29v42L50 92 14 71V29z" fill="none" stroke="{LIME}" stroke-width="4" stroke-linejoin="round"/>'
        f'<g fill="none" stroke="{LIME}" stroke-width="3">'
        '<ellipse cx="39" cy="42" rx="10" ry="5" transform="rotate(-35 39 42)"/>'
        '<ellipse cx="61" cy="42" rx="10" ry="5" transform="rotate(35 61 42)"/>'
        '<path d="M47 31Q44 23 39 21M53 31Q56 23 61 21" stroke-width="2.5" stroke-linecap="round"/></g>'
        f'<circle cx="50" cy="35" r="6" fill="{LIME}"/><ellipse cx="50" cy="58" rx="12" ry="17" fill="{LIME}"/>'
        '<path d="M36 51h28v4H36zm0 9h28v4H36z" fill="#000"/>'
        f'<text x="104" y="56" {WORD} font-size="34" fill="{LIME}" textLength="236" lengthAdjust="spacingAndGlyphs">'
        f'BUMBLEB<tspan fill="none" stroke="{LIME}" stroke-width="1.6">XX</tspan></text>'
        f'<rect x="268" y="66" width="72" height="22" rx="3" fill="{LIME}"/>'
        f'<text x="306" y="82" text-anchor="middle" font-family="Arial,sans-serif" font-weight="700" font-size="14" letter-spacing="4" fill="#000">{suffix}</text>'
    )


def radio_bee(suffix):
    return frame(
        f'<g fill="none" stroke="{LIME}" stroke-width="3">'
        '<ellipse cx="32" cy="35" rx="13" ry="8" transform="rotate(-20 32 35)"/>'
        '<ellipse cx="48" cy="33" rx="11" ry="7" transform="rotate(20 48 33)"/>'
        '<path d="M72 50 80 30" stroke-linecap="round"/>'
        '<path d="M87 22a11 11 0 0 1 0 16M93 16a19 19 0 0 1 0 28" stroke-width="2.5" stroke-linecap="round"/></g>'
        f'<circle cx="80" cy="30" r="3.5" fill="{LIME}"/>'
        f'<path d="M16 52 4 58l12 6z" fill="{LIME}"/><rect x="14" y="44" width="48" height="28" rx="14" fill="{LIME}"/>'
        f'<circle cx="71" cy="58" r="9" fill="{LIME}"/>'
        '<path d="M28 44h6v28h-6zm13 0h6v28h-6z" fill="#000"/>'
        f'<text x="112" y="60" font-family="Segoe UI,Arial,sans-serif" font-weight="700" font-size="42" fill="{LIME}" textLength="232" lengthAdjust="spacingAndGlyphs">'
        f'bumblebx<tspan fill="none" stroke="{LIME}" stroke-width="1.2">x</tspan></text>'
        f'<path d="M224 80H344" stroke="{LIME}" stroke-width="2"/>'
        f'<text x="350" y="86" text-anchor="end" font-family="Arial,sans-serif" font-weight="700" font-size="16" letter-spacing="6" fill="{LIME}">{suffix}</text>'
    )


def monogram(suffix):
    return frame(
        f'<rect x="8" y="8" width="84" height="84" rx="20" fill="none" stroke="{LIME}" stroke-width="4"/>'
        f'<circle cx="40" cy="20" r="3" fill="{LIME}"/><circle cx="60" cy="20" r="3" fill="{LIME}"/>'
        f'<path d="M43 26 41 21M57 26 59 21" stroke="{LIME}" stroke-width="2.5" stroke-linecap="round"/>'
        f'<text x="50" y="80" text-anchor="middle" {WORD} font-size="60" fill="{LIME}">B</text>'
        '<path d="M22 44h56v6H22zm0 15h56v6H22z" fill="#000"/>'
        f'<text x="108" y="56" {WORD} font-size="34" textLength="232" lengthAdjust="spacingAndGlyphs">'
        f'<tspan fill="{LIME}">BUMBLEB</tspan><tspan fill="none" stroke="{LIME}" stroke-width="1.6">XX</tspan></text>'
        f'<rect x="264" y="67" width="76" height="22" rx="11" fill="none" stroke="{LIME}" stroke-width="2"/>'
        f'<text x="304" y="83" text-anchor="middle" font-family="Arial,sans-serif" font-weight="700" font-size="14" letter-spacing="4" fill="{LIME}">{suffix}</text>'
    )


CONCEPTS = [("1-honeycomb", "1 Honeycomb: bee in a honeycomb cell", honeycomb),
            ("2-radio-bee", "2 Radio bee: antenna that transmits", radio_bee),
            ("3-monogram", "3 Monogram: striped B as bee body", monogram)]


def main():
    rows = []
    for slug, title, draw in CONCEPTS:
        cells = []
        for suffix in SUFFIXES:
            svg = draw(suffix)
            name = f"logo-{slug}-{suffix.lower()}.svg"
            with open(os.path.join(OUT, name), "w", encoding="utf-8") as handle:
                handle.write(svg)
            cells.append(f'<div class="c">{svg}<div class="s">{name} &middot; {len(svg)} bytes</div></div>')
        rows.append(f'<h2>{title}</h2><div class="r">{"".join(cells)}</div>')
    page = ('<!DOCTYPE html><html><head><meta charset="utf-8"><title>Bumblebxx logos</title><style>'
            'body{margin:0;padding:24px;background:#000;color:#fff;font-family:Segoe UI,Arial,sans-serif}'
            'h2{color:#32cd32;font-size:16px;margin:18px 0 10px}.r{display:flex;gap:16px;flex-wrap:wrap}'
            '.c{border:1px solid #1f3d1f}.c svg{display:block;width:280px;height:70px}.s{font-size:11px;color:#9a9a9a;padding:4px 6px}</style></head><body>'
            + "".join(rows) + "</body></html>")
    with open(os.path.join(OUT, "preview.html"), "w", encoding="utf-8") as handle:
        handle.write(page)


main()

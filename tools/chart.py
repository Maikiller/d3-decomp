"""Draws the progress picture of the README (docs/img/progress-*.svg) from the ledger."""

THEMES = {
    "light": dict(surface="#ffffff", border="#d1d9e0", ink="#191919", soft="#666666", fill="#257de0",
                  track="#dbe9fa", ramp=["#edf0f3", "#bcd7f7", "#7fb3ee", "#257de0", "#0f4a94"]),
    "dark": dict(surface="#0d1117", border="#30363d", ink="#efefef", soft="#9c9c9c", fill="#338ced",
                 track="#14304f", ramp=["#1b212a", "#17406e", "#1f63ad", "#338ced", "#a5cdf8"]),
}
WIDTH, PAD = 880, 32
SIZES = [(16, "1–16 bytes"), (32, "17–32"), (64, "33–64"), (128, "65–128"), (256, "129–256"),
         (512, "257–512"), (1 << 40, "over 512")]
GROUPS = [("game", "Game"), ("library", "Libraries"), ("generated", "Generated code"), ("shared", "Shared"),
          ("unknown", "Not identified")]
COLUMNS, ROWS, STEP = 102, 16, 8
LEVELS = [(0, "none"), (0.1, "up to 10%"), (0.25, "up to 25%"), (0.5, "up to 50%"), (1, "over 50%")]


def percent(part, whole):
    value = part / whole if whole else 0
    return "<0.1%" if 0 < value < 0.001 else f"{value:.1%}"


def text_map(known, exact):
    """Share of matched code bytes in equal slices of the address range of .text."""
    spans = [(int(f["va"], 16), int(f["size"]), f["va"] in exact) for f in known]
    first, last = min(s[0] for s in spans), max(s[0] + s[1] for s in spans)
    count = COLUMNS * ROWS
    width = -(-(last - first) // count)
    total, done = [0] * count, [0] * count
    for va, size, matched in spans:
        start, end = va - first, va - first + size
        while start < end:
            cell = start // width
            step = min(end, (cell + 1) * width) - start
            total[cell] += step
            done[cell] += step * matched
            start += step
    return [d / t if t else 0 for d, t in zip(done, total)], width


def render(known, rows, theme):
    c = THEMES[theme]
    exact = {r["va"]: int(r["size"]) for r in rows if r["proof"] == "exact"}
    code, matched = sum(int(f["size"]) for f in known), sum(exact.values())
    out, inner = [], WIDTH - 2 * PAD

    def text(x, y, value, size=13, ink="soft", anchor="start", weight=400):
        out.append(f'<text x="{x}" y="{y}" font-size="{size}" font-weight="{weight}" fill="{c[ink]}" text-anchor="{anchor}">{value}</text>')

    def meter(x, y, width, part, whole, height=8):
        out.append(f'<rect x="{x}" y="{y}" width="{width}" height="{height}" rx="{height / 2:g}" fill="{c["track"]}"/>')
        if part:
            fill = width * part / whole
            out.append(f'<rect x="{x}" y="{y}" width="{fill:.1f}" height="{height}" rx="{min(height, fill) / 2:.1f}" fill="{c["fill"]}"/>')

    half = (inner - 40) // 2
    for x, part, whole, label, unit in (
            (PAD, len(exact), len(known), "Functions matched", "functions"),
            (PAD + half + 40, matched, code, "Code matched", "bytes")):
        text(x, 46, label, 14)
        text(x, 90, percent(part, whole), 40, "ink", weight=600)
        text(x + half, 90, f"{part:,} of {whole:,} {unit}", anchor="end")
        meter(x, 106, half, part, whole, 12)

    def table(x, title, entries):
        text(x, 164, title, 14, "ink", weight=600)
        for i, (label, members) in enumerate(entries):
            y, done = 192 + 26 * i, sum(f["va"] in exact for f in members)
            text(x, y, label)
            meter(x + 112, y - 9, half - 112 - 138, done, len(members))
            text(x + half - 82, y, percent(done, len(members)), 13, "ink", "end", 600)
            text(x + half, y, f"of {len(members):,}", 12, anchor="end")

    low, by_size = 0, []
    for high, label in SIZES:
        by_size.append((label, [f for f in known if low < int(f["size"]) <= high]))
        low = high
    table(PAD, "Functions matched, by size", by_size)
    table(PAD + half + 40, "Functions matched, by origin", [(label, [f for f in known if f["group"] == g]) for g, label in GROUPS])

    top = 412
    cells, width = text_map(known, exact)
    text(PAD, top, "Map of the code", 14, "ink", weight=600)
    text(PAD, top + 20, f"The .text section from start to end. Each square is {width / 1024:.1f} KB; the color is the share matched.")
    for i, share in enumerate(cells):
        level = next(n for n, (limit, _) in enumerate(LEVELS) if share <= limit)
        x, y = PAD + STEP * (i % COLUMNS), top + 36 + STEP * (i // COLUMNS)
        out.append(f'<rect x="{x}" y="{y}" width="{STEP - 1}" height="{STEP - 1}" rx="1" fill="{c["ramp"][level]}"/>')
    y = top + 36 + STEP * ROWS + 22
    for i, (_, label) in enumerate(LEVELS):
        x = PAD + 100 * i
        out.append(f'<rect x="{x}" y="{y - 10}" width="11" height="11" rx="2" fill="{c["ramp"][i]}"/>')
        text(x + 17, y, label, 12)
    height = y + 24
    summary = f"{percent(len(exact), len(known))} of the functions and {percent(matched, code)} of the code bytes are byte-identical"
    return "\n".join([
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{WIDTH}" height="{height}" viewBox="0 0 {WIDTH} {height}" role="img" '
        f'aria-label="{summary}" font-family="-apple-system,BlinkMacSystemFont,\'Segoe UI\',\'Noto Sans\',Helvetica,Arial,sans-serif">',
        f'<rect x=".5" y=".5" width="{WIDTH - 1}" height="{height - 1}" rx="10" fill="{c["surface"]}" stroke="{c["border"]}"/>',
        *out, "</svg>", ""])

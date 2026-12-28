"""Draw docs/demo.svg from the CSV of tools/demo.c. Usage: demo | python tools/plot.py"""
import csv
import sys
from pathlib import Path

rows = [{k: float(v) for k, v in r.items()} for r in csv.DictReader(sys.stdin)]
W, LEFT, RIGHT = 760, 70, 20
end = rows[-1]["time_s"]


def x(t):
    return LEFT + t / end * (W - LEFT - RIGHT)


def panel(key, top, height, low, high, ticks, color, label, step=False):
    def y(v):
        return top + height - (v - low) / (high - low) * height
    out = [f'<text x="{LEFT}" y="{top - 12}" class="t">{label}</text>']
    for v in ticks:
        out.append(f'<line x1="{LEFT}" x2="{W - RIGHT}" y1="{y(v):.1f}" y2="{y(v):.1f}" class="g"/>'
                   f'<text x="{LEFT - 8}" y="{y(v) + 4:.1f}" text-anchor="end">{v:g}</text>')
    points, last = [], None
    for r in rows:
        if step and last is not None and r[key] != last:
            points.append(f"{x(r['time_s']):.1f},{y(last):.1f}")
        points.append(f"{x(r['time_s']):.1f},{y(r[key]):.1f}")
        last = r[key]
    out.append(f'<polyline points="{" ".join(points)}" fill="none" stroke="{color}" stroke-width="2.5"/>')
    return "".join(out)


svg = (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} 430" role="img" '
       'aria-label="Battery temperature and coolant flow over time in the demo">'
       '<style>text{font:13px system-ui,sans-serif;fill:#57606a}.t{font-weight:600;fill:#24292f}'
       '.g{stroke:#d0d7de}</style><rect width="100%" height="100%" rx="10" fill="#fff"/>'
       + panel("temp_k", 45, 190, 290, 320, (295, 305, 315), "#c2410c", "Temperature in K (lines = switching thresholds)")
       + panel("flow_kg_s", 285, 95, 0, 0.55, (0.05, 0.25, 0.5), "#3a6ea5", "Coolant flow in kg/s", step=True)
       + "".join(f'<text x="{x(t):.0f}" y="402" text-anchor="middle">{t}</text>' for t in range(0, 4001, 1000))
       + f'<text x="{(LEFT + W - RIGHT) / 2:.0f}" y="421" text-anchor="middle">Time in s</text></svg>\n')
Path(__file__).resolve().parent.parent.joinpath("docs", "demo.svg").write_text(svg, encoding="utf-8")

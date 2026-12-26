#!/usr/bin/env python3
"""Draws logo.svg and logo.png. Needs rsvg-convert. Everything is drawn here from simple shapes. Nothing comes from the game."""
import pathlib, subprocess

HERE = pathlib.Path(__file__).resolve().parent
G = 118                                           # where the ground starts
flutes = "".join(f'<path d="M86 {y} L110 {y - 9} V{y - 1} L86 {y + 8} Z" fill="#8d989c"/>' for y in range(G + 4, 206, 17))
marks = "".join(f'<rect x="{166 if i % 2 else 158}" y="{G + 2 + i * 14}" width="{16 if i % 2 else 24}" height="5" rx="1.500" fill="#fff1cf"/>' for i in range(8))
svg = f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 256 256">
<title>Drill Depth</title>
<defs><clipPath id="c"><rect x="4" y="4" width="248" height="248" rx="52"/></clipPath></defs>
<g clip-path="url(#c)">
<rect width="256" height="256" fill="#1b6e3c"/>
<path d="M0 104 L60 78 L120 98 L190 70 L256 100 V256 H0 Z" fill="#165a31"/>
<path d="M0 {G} H256 V256 H0 Z" fill="#8a4826"/><path d="M0 {G + 48} L70 {G + 40} L140 {G + 50} L256 {G + 42} V256 H0 Z" fill="#6d3820"/><path d="M0 {G + 96} L90 {G + 104} L180 {G + 94} L256 {G + 102} V256 H0 Z" fill="#55291a"/>
<path d="M0 {G - 6} H256 V{G + 4} H0 Z" fill="#7fb84c"/>
<path d="M26 150 L42 144 L50 154 L38 164 Z M214 206 L230 200 L236 212 L222 218 Z M30 212 L44 206 L54 216 L40 224 Z" fill="#b56a42"/>
<rect x="76" y="{G - 6}" width="44" height="104" fill="#2f1710"/><path d="M76 {G + 98} H120 L98 {G + 118} Z" fill="#2f1710"/>
<rect x="86" y="96" width="24" height="110" fill="#c3ccce"/>{flutes}<path d="M84 206 H112 L98 226 Z" fill="#e6ebec"/><path d="M98 206 H112 L98 226 Z" fill="#9aa5a9"/>
<rect x="38" y="30" width="120" height="14" rx="7" fill="#33302d"/><rect x="38" y="28" width="26" height="18" rx="7" fill="#57514c"/><rect x="132" y="28" width="26" height="18" rx="7" fill="#57514c"/>
<path d="M66 40 H130 L126 88 H70 Z" fill="#f7a917"/><path d="M66 40 H86 L87 88 H70 Z" fill="#ffcb5c"/><path d="M114 40 H130 L126 88 H112 Z" fill="#c47a08"/>
<rect x="82" y="54" width="32" height="5" rx="2" fill="#7c5206"/><rect x="82" y="64" width="32" height="5" rx="2" fill="#7c5206"/>
<rect x="78" y="86" width="40" height="16" rx="4" fill="#33302d"/>
<rect x="180" y="{G - 6}" width="7" height="112" rx="3" fill="#fff1cf"/>{marks}
<path d="M150 {G + 88} L132 {G + 78} V{G + 98} Z" fill="#ffd23d"/>
</g></svg>
'''
(HERE / "logo.svg").write_text(svg)
subprocess.run(["rsvg-convert", "-w", "512", str(HERE / "logo.svg"), "-o", str(HERE / "logo.png")], check=True)

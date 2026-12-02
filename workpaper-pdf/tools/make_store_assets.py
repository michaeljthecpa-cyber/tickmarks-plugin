"""Draws the MSIX / Microsoft Store logos from the same artwork as the app icon (tools/make_icon.py)."""
import os, sys
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_icon import draw

out = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "msix", "Assets")
os.makedirs(out, exist_ok=True)

def square(name, size, pad=0.0):
    im = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    inner = max(1, round(size * (1 - 2 * pad)))
    art = draw(1024).resize((inner, inner), Image.LANCZOS)
    im.alpha_composite(art, ((size - inner) // 2, (size - inner) // 2))
    im.save(os.path.join(out, name))

def wide(name, w, h):
    im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    side = round(h * 0.7)
    art = draw(1024).resize((side, side), Image.LANCZOS)
    im.alpha_composite(art, ((w - side) // 2, (h - side) // 2))
    im.save(os.path.join(out, name))

# Unqualified names are the 100% scale; makepri picks the right size at run time.
for scale in (100, 200):
    q = "" if scale == 100 else ".scale-200"
    k = scale / 100
    square(f"StoreLogo{q}.png", round(50 * k))
    square(f"Square44x44Logo{q}.png", round(44 * k))
    square(f"Square150x150Logo{q}.png", round(150 * k), pad=0.2)
    wide(f"Wide310x150Logo{q}.png", round(310 * k), round(150 * k))
# Taskbar / Start list icons without the tile plate.
for t in (16, 24, 32, 48, 256):
    square(f"Square44x44Logo.targetsize-{t}_altform-unplated.png", t)
print("wrote", sorted(os.listdir(out)))

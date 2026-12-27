#!/usr/bin/env python3
"""Icone do standalone Mr. M (Luzia, ciclo 5) — PREVIEW de conceitos.

Nao toca assets do plugin nem render_sprites.py. Reaproveita:
- geometria vetorial do logo da plaqueta (drawMrMLogo, PluginEditor.cpp:
  caixa 95x~30, traco 4.4; aqui 4.8 p/ legibilidade em 32/16 px);
- texturas reais de assets/fundo.png (nogueira da faixa, painel, teclas)
  recortadas, sem alterar o arquivo;
- cores medidas de docs/referencia-medida.md (plaqueta #18130E, faixa
  #7C421F, serigrafia creme, laranja de switch #D46524) e luz de
  cima-esquerda do ciclo 5 (gravacao: fio quente embaixo, sombra em cima).

Uso: python3 tools/render_icon.py   -> docs/icone-preview.png
Formatos finais (.ico/.icns/PNGs + CMake) so apos aprovacao do conceito.
"""
from PIL import Image, ImageDraw, ImageFilter, ImageFont, ImageEnhance
import math, os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
S = 1024  # canvas por conceito (2x do 512 exibido)
CREAM = (237, 227, 208)
FUNDO = Image.open(os.path.join(ROOT, "assets/fundo.png")).convert("RGB")

# recortes do fundo 2560x1648 (faixa sem plaqueta, painel, teclado)
WOOD = FUNDO.crop((180, 745, 1750, 945))
PANEL = FUNDO.crop((1000, 130, 1480, 700))  # entre divisorias
KEYS = FUNDO.crop((330, 960, 2380, 1430))

F_BOLD = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
F_COND = "/usr/share/fonts/truetype/dejavu/DejaVuSansCondensed-Bold.ttf"
F_REG = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"


def cover(tex, w, h):
    """Redimensiona textura p/ cobrir w x h (crop central)."""
    scale = max(w / tex.width, h / tex.height)
    t = tex.resize((round(tex.width * scale), round(tex.height * scale)),
                   Image.LANCZOS)
    x, y = (t.width - w) // 2, (t.height - h) // 2
    return t.crop((x, y, x + w, y + h))


def light(img, strength=26):
    """Luz cima-esquerda + vinheta suave (clima ciclo 5), sem lavar."""
    w, h = img.size
    ov = Image.new("L", (w, h), 0)
    px = ov.load()
    for yy in range(0, h, 4):
        for xx in range(0, w, 4):
            d = math.hypot(xx / w - 0.28, yy / h - 0.18)
            v = max(0, int(strength * (1 - d * 1.15)))
            for dy in range(4):
                for dx in range(4):
                    if xx + dx < w and yy + dy < h:
                        px[xx + dx, yy + dy] = v
    warm = Image.new("RGB", (w, h), (255, 226, 176))
    return Image.composite(Image.blend(img, warm, 0.55), img, ov)


def rounded(img, radius_frac=0.185):
    mask = Image.new("L", img.size, 0)
    ImageDraw.Draw(mask).rounded_rectangle(
        [0, 0, img.width - 1, img.height - 1],
        radius=int(img.width * radius_frac), fill=255)
    out = Image.new("RGBA", img.size, (0, 0, 0, 0))
    out.paste(img, (0, 0), mask)
    # fio de luz na aresta superior + contorno escuro fino
    d = ImageDraw.Draw(out)
    r = int(img.width * radius_frac)
    d.rounded_rectangle([1, 1, img.width - 2, img.height - 2], radius=r,
                        outline=(0, 0, 0, 110), width=3)
    return out


def bezier(p0, p1, p2, p3=None, n=28):
    pts = []
    for i in range(n + 1):
        t = i / n
        if p3 is None:  # quadratica
            x = (1-t)**2*p0[0] + 2*(1-t)*t*p1[0] + t*t*p2[0]
            y = (1-t)**2*p0[1] + 2*(1-t)*t*p1[1] + t*t*p2[1]
        else:           # cubica
            x = (1-t)**3*p0[0] + 3*(1-t)**2*t*p1[0] + 3*(1-t)*t*t*p2[0] + t**3*p3[0]
            y = (1-t)**3*p0[1] + 3*(1-t)**2*t*p1[1] + 3*(1-t)*t*t*p2[1] + t**3*p3[1]
        pts.append((x, y))
    return pts


def logo_paths():
    """Mesma geometria de drawMrMLogo (caixa 95 x 30)."""
    def draw_m(x0):
        return ([(x0, 26), (x0, 7)] + bezier((x0, 7), (x0, 3.8), (x0+3.4, 5.2))
                + [(x0+14, 16.8), (x0+24.6, 5.2)]
                + bezier((x0+24.6, 5.2), (x0+28, 3.8), (x0+28, 7))
                + [(x0+28, 26)])
    r = ([(38.5, 26), (38.5, 11.5)]
         + bezier((38.5, 11.5), (38.5, 9.2), (42, 8.6), (45.2, 9.6))
         + bezier((45.2, 9.6), (48.2, 10.6), (49, 13.2), (48.6, 16.2)))
    return [draw_m(2.2), r, draw_m(64.8)]


def draw_logo(img, cx, cy, width, ink=CREAM, engraved=True):
    """Logo centrado em (cx, cy); gravacao = fio quente abaixo + sombra acima."""
    k = width / 95.0
    ox, oy = cx - width / 2, cy - 15 * k
    passes = []
    if engraved:
        passes += [((255, 226, 176, 46), 0.9), ((0, 0, 0, 150), -0.6)]
    passes += [(ink + (242,), 0.0)]
    for color, dy in passes:
        layer = Image.new("RGBA", img.size, (0, 0, 0, 0))
        d = ImageDraw.Draw(layer)
        wpx = max(2, round(4.5 * k))
        for path in logo_paths():
            pts = [(ox + x * k, oy + y * k + dy * min(k, 1.6)) for x, y in path]
            d.line(pts, fill=color, width=wpx, joint="curve")
            for (x, y) in (pts[0], pts[-1]):  # pontas redondas
                d.ellipse([x-wpx/2, y-wpx/2, x+wpx/2, y+wpx/2], fill=color)
        d.ellipse([ox+52.6*k, oy+21.8*k+dy*min(k,1.6),
                   ox+57.2*k, oy+26.4*k+dy*min(k,1.6)], fill=color)  # ponto do "Mr."
        img.alpha_composite(layer)
    return img


def spaced_text(img, cx, cy, text, size, color, tracking=0.34):
    f = ImageFont.truetype(F_COND, size)
    d = ImageDraw.Draw(img)
    widths = [d.textlength(c, font=f) for c in text]
    total = sum(widths) + tracking * size * (len(text) - 1)
    x = cx - total / 2
    for c, w in zip(text, widths):
        d.text((x, cy - size / 2), c, font=f, fill=color)
        x += w + tracking * size


def screw(d, cx, cy, r):
    d.ellipse([cx-r, cy-r, cx+r, cy+r], fill=(38, 32, 27, 255),
              outline=(12, 10, 8, 255), width=2)
    d.arc([cx-r, cy-r, cx+r, cy+r], 140, 330, fill=(214, 196, 168, 160), width=2)
    d.line([cx-r*0.62, cy+r*0.3, cx+r*0.62, cy-r*0.3],
           fill=(10, 8, 7, 255), width=max(2, r // 3))


def plaque(img, box):
    x0, y0, x1, y1 = box
    sh = Image.new("RGBA", img.size, (0, 0, 0, 0))
    ImageDraw.Draw(sh).rounded_rectangle(
        [x0+6, y0+14, x1+6, y1+14], radius=26, fill=(0, 0, 0, 165))
    img.alpha_composite(sh.filter(ImageFilter.GaussianBlur(14)))
    d = ImageDraw.Draw(img)
    d.rounded_rectangle(box, radius=26, fill=(24, 19, 14, 255),
                        outline=(74, 60, 46, 255), width=3)
    d.line([x0+26, y0+3, x1-26, y0+3], fill=(255, 232, 196, 70), width=3)
    for cx, cy in [(x0+34, y0+34), (x1-34, y0+34), (x0+34, y1-34), (x1-34, y1-34)]:
        screw(d, cx, cy, 13)


def concept_a():
    """A — Plaqueta sobre nogueira (sugestao do Maestro)."""
    tile = Image.new("RGB", (WOOD.width, WOOD.height * 6))
    for i in range(6):
        tile.paste(WOOD if i % 2 == 0 else WOOD.transpose(Image.FLIP_TOP_BOTTOM),
                   (0, i * WOOD.height))
    img = cover(tile, S, S)
    img = ImageEnhance.Color(img).enhance(0.82)
    img = light(ImageEnhance.Brightness(img).enhance(0.94))
    out = rounded(img)
    plaque(out, [S*0.09, S*0.265, S*0.91, S*0.695])  # ~2:1, como a real
    draw_logo(out, S/2, S*0.48, S*0.69)
    spaced_text(out, S/2, S*0.815, "YAGUARETÉ AUDIO", 44, (240, 224, 196, 205))
    return out


def concept_b():
    """B — Mini-instrumento: painel + faixa de madeira + teclas."""
    img = Image.new("RGB", (S, S))
    img.paste(cover(PANEL, S, int(S*0.54)), (0, 0))
    img.paste(cover(WOOD, S, int(S*0.20)), (0, int(S*0.54)))
    img.paste(cover(KEYS, S, int(S*0.27)), (0, int(S*0.73)))
    img = light(img, 20)
    out = rounded(img)
    d = ImageDraw.Draw(out)
    d.line([0, S*0.54, S, S*0.54], fill=(0, 0, 0, 150), width=5)
    d.line([0, S*0.73, S, S*0.73], fill=(0, 0, 0, 170), width=6)
    draw_logo(out, S/2, S*0.27, S*0.73)
    return out


def claw(d, x, y, length, width, angle=-0.78, color=(212, 101, 36, 255)):
    """Garra: lasca curva afilada (assinatura Yaguarete)."""
    pts_l, pts_r = [], []
    for i in range(21):
        t = i / 20
        cx = x + math.sin(angle) * length * t + 26 * math.sin(t * math.pi)
        cy = y + math.cos(angle) * length * t
        w = width * math.sin(math.pi * min(1, t * 1.12)) ** 0.7
        pts_l.append((cx - w/2, cy)); pts_r.append((cx + w/2, cy))
    d.polygon(pts_l + pts_r[::-1], fill=color)


def concept_c():
    """C — Painel preto, logo grande, garra laranja, base de nogueira."""
    img = Image.new("RGB", (S, S))
    img.paste(cover(PANEL, S, int(S*0.86)), (0, 0))
    img.paste(cover(WOOD, S, int(S*0.15)), (0, int(S*0.85)))
    img = light(img, 20)
    out = rounded(img)
    d = ImageDraw.Draw(out)
    for i, dx in enumerate((0, 92, 184)):  # 3 garras, canto sup. direito
        claw(d, S*0.70 + dx, S*0.03, S*0.36, 30,
             color=(212, 101, 36, 235) if i == 1 else (168, 74, 22, 225))
    d.line([0, S*0.85, S, S*0.85], fill=(0, 0, 0, 160), width=5)
    draw_logo(out, S/2, S*0.47, S*0.80)
    spaced_text(out, S/2, S*0.925, "YAGUARETÉ AUDIO", 42, (240, 224, 196, 215))
    return out


def main():
    concepts = [("A — Plaqueta / nogueira", concept_a()),
                ("B — Mini-instrumento", concept_b()),
                ("C — Garra Yaguareté", concept_c())]
    pad, gap, col = 56, 44, 512
    W = pad * 2 + col * 3 + gap * 2
    H = 118 + col + 64 + 196 + 196 + 58
    sheet = Image.new("RGB", (W, H), (32, 26, 22))
    d = ImageDraw.Draw(sheet)
    d.text((pad, 34), "Mr. M — ícone do standalone · preview de conceitos (ciclo 5)",
           font=ImageFont.truetype(F_BOLD, 34), fill=CREAM)
    d.text((pad, 78), "Baseline A/B: hoje não há ícone.  Julgar: leitura do “Mr. M” em 32/16 px "
                      "(tamanho real + ampliado nearest-neighbor, sem suavizar).",
           font=ImageFont.truetype(F_REG, 21), fill=(196, 182, 160))
    y0 = 118
    for i, (name, icon) in enumerate(concepts):
        x = pad + i * (col + gap)
        big = icon.resize((col, col), Image.LANCZOS)
        sheet.paste(big, (x, y0), big)
        d.text((x, y0 + col + 14), name,
               font=ImageFont.truetype(F_BOLD, 27), fill=CREAM)
        # linha 1: tamanhos reais sobre fundo escuro e claro
        ry = y0 + col + 64
        for j, (bg, label) in enumerate([((24, 20, 17), "escuro"),
                                         ((238, 234, 226), "claro")]):
            cx = x + j * 262
            d.rounded_rectangle([cx, ry, cx + 246, ry + 150], radius=14, fill=bg)
            tx = cx + 22
            for sz in (64, 32, 16):
                small = icon.resize((sz, sz), Image.LANCZOS)
                sheet.paste(small, (tx, ry + 92 - sz), small)
                d.text((tx, ry + 104), f"{sz}", font=ImageFont.truetype(F_REG, 19),
                       fill=(150, 138, 120) if j == 0 else (90, 80, 68))
                tx += sz + 34
            d.text((cx + 22, ry + 12), f"real · fundo {label}",
                   font=ImageFont.truetype(F_REG, 19),
                   fill=(196, 182, 160) if j == 0 else (90, 80, 68))
        # linha 2: ampliado nearest (pixel honesto do 32 e do 16)
        ry2 = ry + 196
        for j, sz in enumerate((32, 16)):
            cx = x + j * 262
            d.rounded_rectangle([cx, ry2, cx + 246, ry2 + 176], radius=14,
                                fill=(24, 20, 17))
            mag = icon.resize((sz, sz), Image.LANCZOS).resize(
                (128, 128), Image.NEAREST)
            sheet.paste(mag, (cx + 59, ry2 + 12), mag)
            d.text((cx + 22, ry2 + 146), f"{sz} px ampliado ×{128 // sz}",
                   font=ImageFont.truetype(F_REG, 19), fill=(196, 182, 160))
    d.text((pad, H - 44), "Preview leve p/ julgamento (Tito/Heitor/Severa). Formatos finais "
                          "(.ico/.icns/PNGs) e CMake só após aprovação do conceito.",
           font=ImageFont.truetype(F_REG, 20), fill=(150, 138, 120))
    out = os.path.join(ROOT, "docs/icone-preview.png")
    sheet.save(out)
    print(out, sheet.size)


if __name__ == "__main__":
    main()

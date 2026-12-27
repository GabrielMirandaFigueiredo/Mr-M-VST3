#!/usr/bin/env python3
"""Icone final do standalone Mr. M (Luzia, ciclo 5) — conceito C refinado.

Vereditos Tito/Heitor/Severa (docs/3d-agente-6/7/8): garra Yaguarete
menor e integrada (assinatura sobre a borda do rodape, nao cortes
gaming no canto), painel mais escuro na faixa #241D19-#2F241B, rodape
de nogueira um passo mais escuro, glifo "Mr. M" limpo (sem gravacao/
arranhoes no arco do r; r reforçado) e variantes por tamanho:
  >=128 master completo c/ "YAGUARETE AUDIO"; 64 master sem texto
  (texto nao le <=64 — Severa P0; Tito: texto so >=128);
  32/48 sem texto, logo >=0,875 da largura, fundo liso, garra grossa;
  16/24 desenho dedicado: so "M" (traco >=2 px em 16) + ponto laranja.
Ferramenta de DEV: os PNGs/ICO/ICNS finais sao commitados em
assets/icon/; o CI NAO roda este script (fontes/textura sao locais).
Uso: python3 tools/render_icon_final.py
"""
from PIL import Image, ImageDraw, ImageFilter, ImageFont, ImageEnhance
import math, os, shutil

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "assets", "icon")
CREAM = (237, 227, 208)
ORANGE = (212, 101, 36)
PANEL_FLAT = (33, 25, 20)        # #211914, dentro de #241D19-#2F241B
WOOD_FLAT = (95, 48, 22)         # nogueira escurecida p/ tamanhos pequenos
DARK = (24, 19, 14)              # #18130E (16/24, Tito)
FUNDO = Image.open(os.path.join(ROOT, "assets/fundo.png")).convert("RGB")
WOOD = FUNDO.crop((180, 745, 1750, 945))
PANEL = FUNDO.crop((1000, 130, 1480, 700))
F_BOLD = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
F_COND = "/usr/share/fonts/truetype/dejavu/DejaVuSansCondensed-Bold.ttf"
F_REG = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
SS = 2  # supersampling (master 2048 -> 1024)


def cover(tex, w, h):
    scale = max(w / tex.width, h / tex.height)
    t = tex.resize((round(tex.width * scale), round(tex.height * scale)),
                   Image.LANCZOS)
    x, y = (t.width - w) // 2, (t.height - h) // 2
    return t.crop((x, y, x + w, y + h))


def bezier(p0, p1, p2, p3=None, n=32):
    pts = []
    for i in range(n + 1):
        t = i / n
        if p3 is None:
            x = (1-t)**2*p0[0] + 2*(1-t)*t*p1[0] + t*t*p2[0]
            y = (1-t)**2*p0[1] + 2*(1-t)*t*p1[1] + t*t*p2[1]
        else:
            x = (1-t)**3*p0[0] + 3*(1-t)**2*t*p1[0] + 3*(1-t)*t*t*p2[0] + t**3*p3[0]
            y = (1-t)**3*p0[1] + 3*(1-t)**2*t*p1[1] + 3*(1-t)*t*t*p2[1] + t**3*p3[1]
        pts.append((x, y))
    return pts


def logo_paths():
    """Geometria da plaqueta (caixa 95x30), r reforçado e limpo:
    haste mais alta, arco mais largo/aberto — sem gravacao, sem ticks."""
    def draw_m(x0):
        return ([(x0, 26), (x0, 7)] + bezier((x0, 7), (x0, 3.8), (x0+3.4, 5.2))
                + [(x0+14, 16.8), (x0+24.6, 5.2)]
                + bezier((x0+24.6, 5.2), (x0+28, 3.8), (x0+28, 7))
                + [(x0+28, 26)])
    r = ([(38.5, 26), (38.5, 10.2)]
         + bezier((38.5, 10.2), (38.5, 7.6), (42.2, 7.0), (45.6, 8.2))
         + bezier((45.6, 8.2), (48.8, 9.4), (49.8, 12.6), (49.2, 16.6)))
    return [draw_m(2.2), r, draw_m(64.8)]


def draw_logo(img, cx, cy, width, stroke=4.5, ink=CREAM, shadow=False):
    """Uma passada limpa (supersampled pelo canvas). Sombra suave so no
    master; nada de fio de gravacao (virava franja/arranhao no r)."""
    k = width / 95.0
    ox, oy = cx - width / 2, cy - 15 * k
    passes = [((0, 0, 0, 120), 0.012 * width)] if shadow else []
    passes.append((ink + (255,), 0.0))
    for color, dy in passes:
        layer = Image.new("RGBA", img.size, (0, 0, 0, 0))
        d = ImageDraw.Draw(layer)
        wpx = max(2, round(stroke * k))
        for path in logo_paths():
            pts = [(ox + x * k, oy + y * k + dy) for x, y in path]
            # Segmentos + circulos nas juntas: joint="curve" do PIL
            # gera ticks/arranhoes nas curvas densas (defeito do preview).
            for a, b in zip(pts, pts[1:]):
                d.line([a, b], fill=color, width=wpx)
            for (x, y) in pts:
                d.ellipse([x-wpx/2, y-wpx/2, x+wpx/2, y+wpx/2], fill=color)
        d.ellipse([ox+52.6*k, oy+21.8*k+dy, ox+57.2*k, oy+26.4*k+dy],
                  fill=color)  # ponto do "Mr."
        if shadow and dy:
            layer = layer.filter(ImageFilter.GaussianBlur(width * 0.006))
        img.alpha_composite(layer)


def claw_slash(d, x, y, length, width, color):
    """Corte curto afilado, inclinado ~50 graus (assinatura, nao adesivo)."""
    pts_l, pts_r = [], []
    for i in range(25):
        t = i / 24
        cx = x + length * 0.62 * t + length * 0.05 * math.sin(t * math.pi)
        cy = y - length * 0.78 * t
        w = width * (math.sin(math.pi * min(1, 0.12 + t * 0.95)) ** 0.8)
        pts_l.append((cx - w/2, cy)); pts_r.append((cx + w/2, cy))
    d.polygon(pts_l + pts_r[::-1], fill=color)


def draw_claw(d, S, footer_y, thick=False):
    """Tres cortes pequenos cruzando a borda painel/rodape, a direita —
    integrados ao rodape (Severa), grossos o bastante p/ 32 px (Tito)."""
    length = S * (0.17 if thick else 0.135)
    width = S * (0.030 if thick else 0.021)
    gap = S * (0.052 if thick else 0.044)
    x0 = S * 0.735
    for i in range(3):
        col = ORANGE + (255,) if i == 1 else (176, 78, 24, 255)
        claw_slash(d, x0 + i * gap, footer_y + length * 0.34, length, width, col)


def spaced_text(img, cx, cy, text, size, color, tracking=0.30):
    f = ImageFont.truetype(F_COND, size)
    d = ImageDraw.Draw(img)
    widths = [d.textlength(c, font=f) for c in text]
    total = sum(widths) + tracking * size * (len(text) - 1)
    x = cx - total / 2
    for c, w in zip(text, widths):
        d.text((x, cy - size / 2), c, font=f, fill=color)
        x += w + tracking * size


def finish(img, size, full_bleed=False):
    """Mascara arredondada (ou full-bleed p/ macOS) + fio de aresta
    p/ nao fundir com fundo escuro (Severa) e downscale final."""
    S = img.width
    if full_bleed:
        out = img.convert("RGBA")
    else:
        mask = Image.new("L", (S, S), 0)
        ImageDraw.Draw(mask).rounded_rectangle(
            [0, 0, S - 1, S - 1], radius=int(S * 0.185), fill=255)
        out = Image.new("RGBA", (S, S), (0, 0, 0, 0))
        out.paste(img, (0, 0), mask)
        d = ImageDraw.Draw(out)
        d.rounded_rectangle([SS, SS, S - 1 - SS, S - 1 - SS],
                            radius=int(S * 0.185),
                            outline=(255, 232, 196, 56), width=SS * 2)
    return out.resize((size, size), Image.LANCZOS)


def master(size, text=True, full_bleed=False):
    """C refinado: painel escuro texturizado, logo centrado, rodape de
    nogueira escura c/ garra-assinatura na borda e (se text) a marca."""
    S = 1024 * SS
    img = Image.new("RGB", (S, S))
    fy = int(S * 0.845)
    panel = cover(PANEL, S, fy)
    panel = ImageEnhance.Brightness(panel).enhance(0.79)   # -> faixa alvo
    panel = ImageEnhance.Color(panel).enhance(0.85)
    img.paste(panel, (0, 0))
    wood = cover(WOOD, S, S - fy)
    wood = ImageEnhance.Brightness(wood).enhance(0.80)     # um passo escuro
    wood = ImageEnhance.Color(wood).enhance(0.88)
    img.paste(wood, (0, fy))
    out = img.convert("RGBA")
    d = ImageDraw.Draw(out)
    d.line([0, fy, S, fy], fill=(0, 0, 0, 170), width=5 * SS)
    d.line([0, fy - 3 * SS, S, fy - 3 * SS], fill=(255, 232, 196, 42),
           width=2 * SS)
    draw_claw(d, S, fy)
    draw_logo(out, S / 2, S * 0.43, S * 0.84, shadow=True)
    if text:
        spaced_text(out, S / 2, S * 0.922, "YAGUARETÉ AUDIO", 47 * SS,
                    (240, 224, 196, 228))
    return finish(out, size, full_bleed)


def small_32_48(size, full_bleed=False):
    """32/48: sem texto, logo 0,89 da largura, fundo liso, garra grossa."""
    S = size * 16
    img = Image.new("RGBA", (S, S), PANEL_FLAT + (255,))
    fy = int(S * 0.86)
    d = ImageDraw.Draw(img)
    d.rectangle([0, fy, S, S], fill=WOOD_FLAT + (255,))
    draw_claw(d, S, fy, thick=True)
    draw_logo(img, S / 2, S * 0.42, S * 0.89, stroke=5.4)
    return finish(img, size, full_bleed)


def tiny_16_24(size, full_bleed=False):
    """16/24 dedicado: so 'M' creme (traco >=2 px em 16, altura ~10/16)
    + ponto laranja como o '.' do 'Mr.', fundo liso #18130E."""
    S = size * 32
    img = Image.new("RGBA", (S, S), DARK + (255,))
    d = ImageDraw.Draw(img)
    # M desenhado na grade do tamanho final: x 2..11,5 / y 3..13 em 16
    u = S / 16.0
    stroke = round(2.3 * u)
    pts = [(2.6*u, 13*u), (2.6*u, 4.2*u), (6.4*u, 9.6*u),
           (10.2*u, 4.2*u), (10.2*u, 13*u)]
    # cantos superiores arredondados via circulos nas juntas
    d.line(pts, fill=CREAM + (255,), width=stroke, joint="curve")
    for (x, y) in pts:
        d.ellipse([x-stroke/2, y-stroke/2, x+stroke/2, y+stroke/2],
                  fill=CREAM + (255,))
    r = 1.35 * u  # ponto laranja (garra reduzida a assinatura de cor)
    cx, cy = 13.1 * u, 12.1 * u
    d.ellipse([cx-r, cy-r, cx+r, cy+r], fill=ORANGE + (255,))
    if full_bleed:
        return img.resize((size, size), Image.LANCZOS)
    mask = Image.new("L", (S, S), 0)
    ImageDraw.Draw(mask).rounded_rectangle(
        [0, 0, S - 1, S - 1], radius=int(3 * u), fill=255)
    out = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    out.paste(img, (0, 0), mask)
    return out.resize((size, size), Image.LANCZOS)


_MASTER_CACHE = {}


def variant(size, full_bleed=False):
    if size <= 24:
        return tiny_16_24(size, full_bleed)
    if size <= 48:
        return small_32_48(size, full_bleed)
    key = (size >= 128, full_bleed)
    if key not in _MASTER_CACHE:
        _MASTER_CACHE[key] = master(1024, text=key[0], full_bleed=full_bleed)
    m = _MASTER_CACHE[key]
    return m if size == 1024 else m.resize((size, size), Image.LANCZOS)


def main():
    os.makedirs(OUT, exist_ok=True)
    sizes = [16, 24, 32, 48, 64, 128, 256, 512]
    icons = {}
    for sz in sizes + [1024]:
        icons[sz] = variant(sz)
        icons[sz].save(os.path.join(OUT, f"icon-{sz}.png"))
    # macOS: master full-bleed quadrado (o Dock aplica a mascara)
    mac = {sz: variant(sz, full_bleed=True)
           for sz in (16, 32, 64, 128, 256, 512, 1024)}
    mac[1024].save(os.path.join(OUT, "icon-macos-1024.png"))
    mac[512].save(os.path.join(OUT, "icon-macos-512.png"))
    # .ico multi-tamanho com imagens DISTINTAS por tamanho (Tito)
    ico_sizes = [16, 24, 32, 48, 64, 128, 256]
    icons[256].save(os.path.join(OUT, "mr-m.ico"), format="ICO",
                    append_images=[icons[s] for s in ico_sizes[:-1]])
    # .icns manual (chunks PNG): o Pillow omite icp4/icp5 (16/32 1x).
    import io, struct
    chunks = [(b"icp4", mac[16]), (b"icp5", mac[32]), (b"icp6", mac[64]),
              (b"ic07", mac[128]), (b"ic08", mac[256]), (b"ic09", mac[512]),
              (b"ic10", mac[1024]), (b"ic11", mac[32]), (b"ic12", mac[64]),
              (b"ic13", mac[256]), (b"ic14", mac[512])]
    body = b""
    for typ, im in chunks:
        buf = io.BytesIO(); im.save(buf, format="PNG", optimize=True)
        data = buf.getvalue()
        body += typ + struct.pack(">I", len(data) + 8) + data
    with open(os.path.join(OUT, "mr-m.icns"), "wb") as f:
        f.write(b"icns" + struct.pack(">I", len(body) + 8) + body)
    # Linux hicolor
    for sz in sizes:
        d = os.path.join(OUT, "hicolor", f"{sz}x{sz}", "apps")
        os.makedirs(d, exist_ok=True)
        shutil.copyfile(os.path.join(OUT, f"icon-{sz}.png"),
                        os.path.join(d, "mr-m.png"))
    preview(icons)
    for f in sorted(os.listdir(OUT)):
        p = os.path.join(OUT, f)
        if os.path.isfile(p):
            print(f, os.path.getsize(p))


def preview(icons):
    """docs/icone-final-preview.png: final em 512/64/32/16 fundos
    escuro/claro + ampliados + A/B contra os conceitos julgados."""
    old = Image.open(os.path.join(ROOT, "docs/icone-preview.png")).convert("RGB")
    tiles = [old.crop((56 + i * 556, 118, 56 + i * 556 + 512, 630))
             for i in range(3)]  # A, B, C originais
    pad, col = 56, 512
    W = pad * 2 + col + 44 + 700
    H = 1360
    sheet = Image.new("RGB", (W, H), (32, 26, 22))
    d = ImageDraw.Draw(sheet)
    d.text((pad, 30), "Mr. M — ícone final (ciclo 5, conceito C refinado)",
           font=ImageFont.truetype(F_BOLD, 34), fill=CREAM)
    d.text((pad, 74), "Garra-assinatura na borda do rodapé · painel/rodapé mais escuros · "
                      "glifo limpo · variantes 32/48 e 16/24 dedicadas.",
           font=ImageFont.truetype(F_REG, 21), fill=(196, 182, 160))
    y0 = 118
    sheet.paste(icons[512], (pad, y0), icons[512])
    d.text((pad, y0 + col + 14), "FINAL — C refinado (512)",
           font=ImageFont.truetype(F_BOLD, 27), fill=CREAM)
    # tamanhos reais escuro/claro
    ry = y0 + col + 64
    for j, (bg, label) in enumerate([((24, 20, 17), "escuro"),
                                     ((238, 234, 226), "claro")]):
        cx = pad + j * 262
        d.rounded_rectangle([cx, ry, cx + 246, ry + 150], radius=14, fill=bg)
        tx = cx + 20
        for sz in (64, 32, 16):
            sheet.paste(icons[sz], (tx, ry + 94 - sz), icons[sz])
            d.text((tx, ry + 106), f"{sz}", font=ImageFont.truetype(F_REG, 19),
                   fill=(150, 138, 120) if j == 0 else (90, 80, 68))
            tx += sz + 36
        d.text((cx + 20, ry + 12), f"real · fundo {label}",
               font=ImageFont.truetype(F_REG, 19),
               fill=(196, 182, 160) if j == 0 else (90, 80, 68))
    # ampliados nearest dos dedicados
    ry2 = ry + 196
    for j, sz in enumerate((32, 16)):
        cx = pad + j * 262
        d.rounded_rectangle([cx, ry2, cx + 246, ry2 + 176], radius=14,
                            fill=(24, 20, 17))
        mag = icons[sz].resize((128, 128), Image.NEAREST)
        sheet.paste(mag, (cx + 59, ry2 + 12), mag)
        d.text((cx + 20, ry2 + 146), f"{sz} px ×{128 // sz} dedicado",
               font=ImageFont.truetype(F_REG, 19), fill=(196, 182, 160))
    # coluna A/B: conceitos julgados vs final, 256 cada
    bx = pad + col + 44
    d.text((bx, y0), "A/B vs conceitos julgados (256)",
           font=ImageFont.truetype(F_BOLD, 24), fill=CREAM)
    labels = ["A — Plaqueta (descartado)", "B — Mini-instrumento (descartado)",
              "C — Garra original (julgado)", "C refinado — FINAL"]
    imgs = [t.resize((256, 256), Image.LANCZOS) for t in tiles] + [icons[256]]
    for i, (lab, im) in enumerate(zip(labels, imgs)):
        yy = y0 + 44 + i * 262
        if i == 3:
            d.rounded_rectangle([bx - 8, yy - 8, bx + 264, yy + 264],
                                radius=16, outline=ORANGE, width=3)
        sheet.paste(im, (bx, yy), im if im.mode == "RGBA" else None)
        d.text((bx + 276, yy + 108), lab,
               font=ImageFont.truetype(F_REG, 20), fill=(196, 182, 160))
    d.text((pad, H - 40), "Formatos em assets/icon/ (PNG 16–1024, .ico/.icns multi, hicolor). "
                          "64 sem texto da marca; texto só ≥128 (legibilidade).",
           font=ImageFont.truetype(F_REG, 20), fill=(150, 138, 120))
    out = os.path.join(ROOT, "docs/icone-final-preview.png")
    sheet.save(out)
    print(out, sheet.size)


if __name__ == "__main__":
    main()

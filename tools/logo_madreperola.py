#!/usr/bin/env python3
"""Onca ENTALHADA preenchida com MADREPEROLA (inlay perolado iridescente),
posicao aprovada (CX=350,CY=847 fundo 2560x1648), sob a iluminacao local.
Aplica nos assets (fundo.png/.jpg/.b64) a partir do fundo limpo. Escolhida por Gabriel 27/12/2026 23h51."""
import base64, io
import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

CX, CY, SIZE = 350, 847, 190
rng = np.random.default_rng(20261227)
fundo = Image.open(".backup-logo-queimada/fundo.png").convert("RGB")
box = (CX-SIZE//2, CY-SIZE//2, CX+SIZE//2, CY+SIZE//2)
region = np.asarray(fundo.crop(box)).astype(np.float32)
logo = Image.open("docs/logo/logo-opcao1.png").convert("RGB").resize((SIZE,SIZE), Image.LANCZOS)
lum = np.asarray(logo).astype(np.float32).max(axis=2)/255.0
mask_img = Image.fromarray((np.clip(lum*1.2,0,1)*255).astype(np.uint8))

def arr(i): return np.asarray(i).astype(np.float32)/255.0
def blur(a,r): return arr(Image.fromarray((np.clip(a,0,1)*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(r)))
def dil(n): return mask_img.filter(ImageFilter.MaxFilter(n))

light = blur(region.mean(axis=2)/255.0, 18); light /= max(light.mean(),1e-6)
grain = region/np.maximum(region.mean(axis=2,keepdims=True),1.0)
# ruido em duas escalas: placas de nacre + granulado fino
def noise_field(cells, blur_r):
    n = rng.random((cells,cells)).astype(np.float32)
    return arr(Image.fromarray((n*255).astype(np.uint8)).resize((SIZE,SIZE),Image.BICUBIC).filter(ImageFilter.GaussianBlur(blur_r)))
noise = noise_field(SIZE//4, 3)
plates = noise_field(SIZE//14, 6)   # dominios grandes da madreperola
fine = noise_field(SIZE//2, 1)
yy,xx = np.mgrid[0:SIZE,0:SIZE].astype(np.float32)

def carve(groove, tint, shadow_s, hilite_s, wall=2):
    shadow = np.clip(np.roll(groove,(-wall,-wall),(0,1))-groove,0,1)
    hilite = np.clip(np.roll(groove,(wall,wall),(0,1))-groove,0,1)
    cut = region*np.array(tint,np.float32)*(0.7+0.5*grain)*light[...,None]
    op = region*(1-groove[...,None]) + cut*groove[...,None]
    op *= (1-shadow_s*shadow[...,None])
    op += hilite[...,None]*np.array([34.,22.,12.],np.float32)*hilite_s*light[...,None]
    return op

# sulco entalhado (mesma geometria da opcao 5 dourada)
g = blur(arr(dil(7)),0.9)
op = carve(g, [0.42,0.35,0.30], 0.7, 1.2, wall=3)

# --- MADREPEROLA: base branco perolado + iridescencia rosa/verde/azul ---
# fase varia com a posicao (angulo de incidencia simulado) e com as placas
phase = (xx*0.9 - yy*0.55)/SIZE*2.2 + plates*2.6 + noise*0.7
# reflexo especular diagonal, como a luz do plugin pegando o nacre
sheen = 0.66 + 0.45*np.exp(-(((xx-yy*0.6)-40)/85.0)**2)
base = np.array([218.,211.,203.],np.float32)  # branco perolado quente
iri = np.stack([
    24*np.sin(phase*2.1),          # rosa <-> verde no R
    20*np.sin(phase*2.1+2.1),      # verde no G
    28*np.sin(phase*2.1+4.2),      # azul/violeta no B
], axis=2).astype(np.float32)
pearl = (base + iri) * sheen[...,None] * light[...,None]
pearl *= (0.88 + 0.22*noise[...,None]) * (0.92 + 0.14*fine[...,None])  # variacao das placas
pearl *= (0.85 + 0.25*grain)  # veio/luz da madeira atravessando de leve
# junta escura entre o nacre e a parede do sulco (sombra de assentamento)
pm = blur(arr(dil(3)),0.8)
joint = np.clip(blur(arr(dil(5)),0.8) - pm, 0, 1)
op *= (1-0.45*joint[...,None])
op = op*(1-0.96*pm[...,None]) + np.clip(pearl,0,255)*(0.96*pm[...,None])

# aplica no fundo do plugin (assets) a partir do fundo limpo
applied = fundo.copy(); applied.paste(Image.fromarray(np.clip(op,0,255).astype(np.uint8)),(CX-SIZE//2,CY-SIZE//2))
applied.save("assets/fundo.png")
buf = io.BytesIO(); applied.save(buf,"JPEG",quality=92,subsampling=0)
open("assets/fundo.jpg","wb").write(buf.getvalue())
open("assets/fundo.jpg.b64","w").write(base64.b64encode(buf.getvalue()).decode())
print("assets fundo.png/.jpg/.b64 atualizados")

pad_x,pad_y = 130,55
wide = fundo.crop((CX-SIZE//2-pad_x,CY-SIZE//2-pad_y,CX+SIZE//2+pad_x,CY+SIZE//2+pad_y))
close = wide.copy(); close.paste(Image.fromarray(np.clip(op,0,255).astype(np.uint8)),(pad_x,pad_y))
close.resize((close.width*2,close.height*2),Image.LANCZOS).save("docs/logo-madreperola-close-v2.png")
print("docs/logo-madreperola-close-v2.png")

# painel inteiro do plugin (composto sobre o fundo limpo, sem tocar assets)
full = fundo.copy(); full.paste(Image.fromarray(np.clip(op,0,255).astype(np.uint8)),(CX-SIZE//2,CY-SIZE//2))
full.resize((1280,824),Image.LANCZOS).save("painel-logo-madreperola-v2.png")
print("painel-logo-madreperola-v2.png")

# painel comparativo: madreperola x dourado x entalhe (opcao 1 guardada)
font = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",30)
cells = [("MADREPEROLA (nova)", close)]
for name, fn in [("DOURADO NO CORTE","docs/logo-entalhe-opcao-5-dourado-no-corte-close-v1.png"),
                 ("ENTALHE - OPCAO 1","docs/logo-opcao1-entalhe-cor.png")]:
    try:
        im = Image.open(fn).convert("RGB").resize(close.size, Image.LANCZOS)
        cells.append((name, im))
    except Exception as e:
        print("sem", fn, e)
W,H = close.width, close.height
panel = Image.new("RGB",(W*len(cells)+20,H+54),(24,18,12)); d = ImageDraw.Draw(panel)
for i,(name,c) in enumerate(cells):
    x = 10+i*W
    panel.paste(c,(x,10)); d.text((x+6,10+H+6),name,font=font,fill=(240,220,180))
panel.save("docs/logo-madreperola-painel-v2.png"); print("docs/logo-madreperola-painel-v2.png", panel.size)

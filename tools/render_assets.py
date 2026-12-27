#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Otto (marceneiro) + Luzia (fotografa, materiais/luz) — fundo 3D do Mr. M.
Ciclo 5 Luzia (Gabriel: "iluminacao bonita, ainda modesta; cabe deixar
mais visivel e artistica"): MESMA direcao de chave aprovada (knobs/MODE
aprovados nao mudam), contraste de estudio anos 70 reforcado — chave
menor/mais forte, ambiente/preenchimento mais baixos (sombra vira
sombra), faixa de topo mais estreita/forte (fio de luz na testeira e
na aresta da faixa), rim frio sutil atras-direita separando o gabinete
do fundo, poca de luz quente do backdrop mais presente e deslocada
p/ cima-esquerda, AO de recesso do painel mais fundo, plaqueta com
glint de borda mais legivel. Geometria/ancoras/layout intactos; ver
docs/3d-agente-3-luzia.md, secao "Ciclo 5".
Ciclo 4 ADENDO Luzia (Gabriel 14h50: iluminacao/sombras cinematograficas):
chave quente menor/mais lateral e baixa (sombra definida p/ baixo-direita,
testeira->painel, faixa->teclado), ambiente/preenchimento cortados (AO
real nos recessos), bounce alinhado a chave, fundo radial centro quente
+ vinheta 22%. Geometria/ancoras/cores aprovadas intactas; ver
docs/3d-agente-3-luzia.md, secao "Ciclo 4 adendo".
Ciclo 4 (ajuste fino pos-Severa/Heitor ciclo 3, so reprovados):
jacks GLIDE/DECAY menores c/ aro metalico definido (sem olhos ovais),
fendas sem moldura-trilho/vazios laterais (abertura escura rente de
11mm; roda da Vera ~13,5px cena preenche ~70%), veio da faixa mais
calmo e labio um passo mais claro, pretas c/ fio de luz no topo e
frente menos marrom. Proporcoes/ancoras/fundo radial do ciclo 3
intactos.
Luzia 27/12/2026: nogueira/painel/plaqueta/teclas/luz refinados conforme
spec da Dora (docs/3d-agente-5-dora.md) e relatorio docs/3d-agente-3-luzia.md.
Geometria e camera do Otto intactas (contrato de ancoras preservado).

Modela proceduralmente o gabinete (testeira, cheeks, faixa de madeira com
plaqueta em branco, lábio frontal), painel preto limpo (sem serigrafia, sem
knobs/rockers — sprites e texto são desenhados por código), teclado completo
44 teclas (26 brancas, F a C), painel esquerdo com fendas das rodas e jacks
GLIDE/DECAY, e fundo escuro de estúdio com vinheta.

CONTRATO DE INTEGRAÇÃO (cena lógica 1280x824; render 2560x1648 = 2x):
  - Painel preto:        cena x72..1208,  y78..367
  - Faixa de madeira:    cena y367..482   (plaqueta ~x975..1145, y387..470, centro (1060,428))
  - Teclado:             cena x209..1208, y487..702
  - Painel esquerdo:     cena x72..209,   y487..702
    fendas centradas em x126 e x182, y538..647; jacks em (96,513) e (96,544)
  - Divisórias de seção: cena x228/479/773/1024/1163 (design 195/466/784/1055/1205)

A câmera é auto-calibrada (shift + dolly) para o painel cair no retângulo do
contrato; os demais âncoras são impressos no log para conferência. Focal longa
(180 mm) mantém o grid dos controles praticamente reto; o gabinete tem taper
físico leve (frente mais estreita) para compensar a perspectiva e os retângulos
do painel e do teclado terem a mesma largura na imagem, como no contrato.

Uso:
  blender -b --python tools/render_assets.py -- \
      --out assets/fundo.png --width 2560 --samples 144 --threshold 0.01
  (preview: --width 1280 --samples 64 --threshold 0.02)

Build sem OpenImageDenoiser: use_denoising=False + adaptive sampling.
"""
import argparse
import math
import os
import sys
import time

import bpy
from bpy_extras.object_utils import world_to_camera_view
from mathutils import Matrix, Vector

# ---------------------------------------------------------------- parâmetros
# Dimensões em metros, derivadas das razões do contrato (ver relatório).
PANEL_HALF = 0.340        # meia-largura interna do painel (largura 0.680)
PANEL_H = 0.1796           # altura do painel ao longo da inclinação
PANEL_TILT = math.radians(24.0)   # inclinação do painel (topo para trás)
KB_HALF = 0.3328          # meia-largura interna na frente (taper anti-perspectiva)
KB_DEPTH = 0.191          # comprimento real da branca (fundo sob a faixa)
KB_VIS = 0.180            # profundidade visivel (frente -> borda da faixa)
KB_FRONT_Y = 0.022        # frente das teclas (recuo p/ casar o contrato)
KB_BACK_HALF = 0.3388      # meia-largura interna no fundo do teclado (cunha)          # profundidade do teclado (frente y=0 até o fundo)
LEFT_W = 0.078           # largura do painel esquerdo das rodas
BAND_BACK_Y, BAND_BACK_Z = 0.280, 0.153   # aresta traseira da faixa (= base do painel)
BAND_FRONT_Y, BAND_FRONT_Z = 0.208, 0.130  # aresta frontal da faixa (= fundo do teclado)
KEY_TOP_Z = 0.122
CHEEK_T = 0.018           # espessura das laterais de madeira

ELEVATION = math.radians(42.0)    # câmera acima e à frente, como o mockup
FOCAL_MM = 220.0                  # focal longa: grid reto, trapézio suave
CAM_TARGET = Vector((0.0, 0.170, 0.190))
CAM_DIST0 = 5.0

# Âncoras do contrato em px da cena lógica 1280x824 (x, y a partir do topo).
SCENE_W, SCENE_H = 1280.0, 824.0
TARGETS = {
    "painel_TL": (72, 78), "painel_TR": (1208, 78),
    "painel_BL": (72, 367), "painel_BR": (1208, 367),
    "teclado_fundo_esq": (209, 487), "teclado_frente_esq": (209, 702),
    "teclado_frente_dir": (1208, 702),
    "esq_TL": (72, 487), "esq_BL": (72, 702),
    "fenda_pitch": (126, 592), "fenda_mod": (182, 592),
    "jack_glide": (96, 513), "jack_decay": (96, 544),
    "plaqueta_centro": (1061, 432),
}

# Frames locais -------------------------------------------------------------
# Painel: u = direita, v = sobe pela inclinação, n = normal (frente/cima).
PU = Vector((1, 0, 0))
PV = Vector((0, math.sin(PANEL_TILT), math.cos(PANEL_TILT)))
PN = Vector((0, -math.cos(PANEL_TILT), math.sin(PANEL_TILT)))
PANEL_ORIGIN = Vector((0, BAND_BACK_Y, BAND_BACK_Z))  # centro da base do painel


def panel_point(u, v, d=0.0):
    return PANEL_ORIGIN + PU * u + PV * v + PN * d


# Faixa de madeira: s = da aresta traseira para a frontal, ao longo da rampa.
_band_dir = Vector((0, BAND_BACK_Y - BAND_FRONT_Y, BAND_BACK_Z - BAND_FRONT_Z))
BAND_LEN = _band_dir.length
BS = _band_dir / BAND_LEN                       # sobe do teclado para o painel
BN = Vector((0, -BS.z, BS.y))                   # normal da faixa (frente/cima)
BAND_ORIGIN = Vector((0, BAND_FRONT_Y, BAND_FRONT_Z))  # s=0 na aresta frontal


def band_point(u, s, d=0.0):
    return BAND_ORIGIN + PU * u + BS * s + BN * d


def half_at(y):
    """Meia-largura interna ao longo do teclado (cunha anti-perspectiva)."""
    t = (y - KB_FRONT_Y) / KB_DEPTH
    return KB_HALF + t * (KB_BACK_HALF - KB_HALF)


def basis_matrix(x_axis, y_axis, z_axis):
    m = Matrix.Identity(3)
    m.col[0], m.col[1], m.col[2] = x_axis, y_axis, z_axis
    return m


PANEL_BASIS = basis_matrix(PU, PV, PN)
BAND_BASIS = basis_matrix(PU, BS, BN)
IDENT_BASIS = Matrix.Identity(3)

# ---------------------------------------------------------------- materiais


def _set(node, name, value):
    if name in node.inputs:
        node.inputs[name].default_value = value


def principled(mat):
    return mat.node_tree.nodes["Principled BSDF"]


def srgb(hexstr):
    """'#7A4526' -> RGBA linear (albedo PBR sob luz neutra, spec Dora)."""
    h = hexstr.lstrip('#')
    out = []
    for i in (0, 2, 4):
        c = int(h[i:i + 2], 16) / 255.0
        out.append(c / 12.92 if c <= 0.04045 else ((c + 0.055) / 1.055) ** 2.4)
    return tuple(out) + (1.0,)


def _node(nt, typ, **kw):
    n = nt.nodes.new(typ)
    for k, v in kw.items():
        _set(n, k, v)
    return n


def _mapping(nt, src, scale, offset=(0, 0, 0)):
    m = nt.nodes.new("ShaderNodeMapping")
    m.inputs["Scale"].default_value = scale
    m.inputs["Location"].default_value = offset
    nt.links.new(src, m.inputs["Vector"])
    return m


def _ramp(nt, stops):
    r = nt.nodes.new("ShaderNodeValToRGB")
    r.color_ramp.elements[0].position, r.color_ramp.elements[0].color = stops[0]
    r.color_ramp.elements[1].position, r.color_ramp.elements[1].color = stops[-1]
    for pos, col in stops[1:-1]:
        e = r.color_ramp.elements.new(pos)
        e.color = col
    return r


def _multiply(nt, color_out, fac_out_or_value):
    mix = nt.nodes.new("ShaderNodeMixRGB")
    mix.blend_type = 'MULTIPLY'
    if isinstance(fac_out_or_value, float):
        mix.inputs["Fac"].default_value = fac_out_or_value
    nt.links.new(color_out, mix.inputs["Color1"])
    return mix


def make_wood(name, axis='x', offset=(0, 0, 0),
              palette=('#241207', '#3E2412', '#754622', '#83522A', '#96643A'),
              rough=(0.48, 0.62), coat=0.18, scratch=0.15, specular=0.5,
              warp_amp=0.11, distortion=0.35):
    """Nogueira acetinada (Dora §2): albedo base #7A4526, veio reto calmo mas
    irregular — bandas largas deformadas por warp de baixa frequencia, estrias
    finas alongadas, manchas de cor (avermelhado<->marrom-cinzento), poros
    pontilhados (albedo+bump), micro-riscos deterministicos ao longo do veio.
    axis='x': veio ao longo de X (testeira/faixa/labio); 'y': ao longo de Y
    (cheeks). Coordenadas de objeto: veio continuo entre pecas."""
    if axis == 'x':
        main_s, streak_s = (1.5, 15.0, 15.0), (0.7, 48.0, 48.0)
        pore_s, scratch_s = (7.0, 150.0, 150.0), (2.5, 240.0, 240.0)
        warp_axes = (0.0, 1.0, 0.55)
    else:
        main_s, streak_s = (12.0, 1.5, 12.0), (40.0, 0.7, 40.0)
        pore_s, scratch_s = (150.0, 7.0, 150.0), (240.0, 2.5, 240.0)
        warp_axes = (1.0, 0.0, 0.55)
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = principled(mat)
    links = nt.links
    tex = nt.nodes.new("ShaderNodeTexCoord")
    obj = tex.outputs["Object"]

    # warp: deforma as bandas (mata o periodo regular do procedural)
    warp_map = _mapping(nt, obj, (2.0, 2.0, 2.0),
                        (offset[0] * 3, offset[1] * 3, offset[2] * 3))
    warp_noise = _node(nt, "ShaderNodeTexNoise", Scale=1.6, Detail=4.0,
                       Roughness=0.65)
    links.new(warp_map.outputs["Vector"], warp_noise.inputs["Vector"])
    warp_range = nt.nodes.new("ShaderNodeMapRange")
    warp_range.inputs["From Min"].default_value = 0.15
    warp_range.inputs["From Max"].default_value = 0.85
    warp_range.inputs["To Min"].default_value = -warp_amp
    warp_range.inputs["To Max"].default_value = warp_amp
    links.new(warp_noise.outputs["Fac"], warp_range.inputs["Value"])
    combine = nt.nodes.new("ShaderNodeCombineXYZ")
    for i, ax in enumerate(warp_axes):
        if ax == 0.0:
            combine.inputs[i].default_value = 0.0
        elif ax == 1.0:
            links.new(warp_range.outputs["Result"], combine.inputs[i])
        else:
            mul = nt.nodes.new("ShaderNodeMath")
            mul.operation = 'MULTIPLY'
            mul.inputs[1].default_value = ax
            links.new(warp_range.outputs["Result"], mul.inputs[0])
            links.new(mul.outputs[0], combine.inputs[i])
    main_map = _mapping(nt, obj, main_s, offset)
    add = nt.nodes.new("ShaderNodeVectorMath")
    add.operation = 'ADD'
    links.new(main_map.outputs["Vector"], add.inputs[0])
    links.new(combine.outputs["Vector"], add.inputs[1])

    # bandas principais
    grain = _node(nt, "ShaderNodeTexNoise", Scale=3.0, Detail=7.0,
                  Roughness=0.72, Distortion=distortion)
    grain.noise_dimensions = '3D'
    links.new(add.outputs["Vector"], grain.inputs["Vector"])
    p = [srgb(c) for c in palette]
    ramp = _ramp(nt, [(0.08, p[0]), (0.40, p[1]), (0.66, p[2]),
                      (0.86, p[3]), (0.97, p[4])])
    links.new(grain.outputs["Fac"], ramp.inputs["Fac"])
    color = ramp.outputs["Color"]

    # estrias finas alongadas
    streak_map = _mapping(nt, obj, streak_s, offset)
    streak = _node(nt, "ShaderNodeTexNoise", Scale=2.0, Detail=4.0,
                   Roughness=0.8)
    links.new(streak_map.outputs["Vector"], streak.inputs["Vector"])
    streak_ramp = _ramp(nt, [(0.0, (0.56, 0.55, 0.54, 1)),
                             (0.45, (0.92, 0.91, 0.90, 1)),
                             (0.75, (1.07, 1.05, 1.02, 1)),
                             (1.0, (0.78, 0.77, 0.76, 1))])
    links.new(streak.outputs["Fac"], streak_ramp.inputs["Fac"])
    mix = _multiply(nt, color, 0.88)
    links.new(streak_ramp.outputs["Color"], mix.inputs["Color2"])
    color = mix.outputs["Color"]

    # manchas de cor de baixa frequencia (matiz avermelhado <-> cinzento)
    patch_map = _mapping(nt, obj, (1.1, 1.1, 1.1),
                         (offset[0] + 0.41, offset[1] + 0.17, offset[2] + 0.29))
    patch = _node(nt, "ShaderNodeTexNoise", Scale=1.4, Detail=3.0,
                  Roughness=0.6)
    links.new(patch_map.outputs["Vector"], patch.inputs["Vector"])
    patch_ramp = _ramp(nt, [(0.0, (0.90, 0.83, 0.82, 1)),
                            (0.5, (1.0, 0.97, 0.94, 1)),
                            (1.0, (1.07, 0.98, 0.88, 1))])
    links.new(patch.outputs["Fac"], patch_ramp.inputs["Fac"])
    mix = _multiply(nt, color, 0.75)
    links.new(patch_ramp.outputs["Color"], mix.inputs["Color2"])
    color = mix.outputs["Color"]

    # poros: pontilhado escuro alongado
    pore_map = _mapping(nt, obj, pore_s, offset)
    pore = _node(nt, "ShaderNodeTexNoise", Scale=1.8, Detail=2.0,
                 Roughness=0.9)
    links.new(pore_map.outputs["Vector"], pore.inputs["Vector"])
    pore_ramp = _ramp(nt, [(0.0, (1, 1, 1, 1)), (0.62, (1, 1, 1, 1)),
                           (0.86, (0.60, 0.58, 0.56, 1)),
                           (1.0, (0.52, 0.50, 0.48, 1))])
    links.new(pore.outputs["Fac"], pore_ramp.inputs["Fac"])
    mix = _multiply(nt, color, 0.85)
    links.new(pore_ramp.outputs["Color"], mix.inputs["Color2"])
    color = mix.outputs["Color"]

    # micro-riscos claros e esparsos ao longo do veio (desgaste deterministico)
    if scratch > 0:
        scr_map = _mapping(nt, obj, scratch_s,
                           (offset[0] + 0.73, offset[1] + 0.31, offset[2] + 0.11))
        scr = _node(nt, "ShaderNodeTexNoise", Scale=1.5, Detail=1.0,
                    Roughness=0.9)
        links.new(scr_map.outputs["Vector"], scr.inputs["Vector"])
        scr_ramp = _ramp(nt, [(0.0, (0, 0, 0, 1)), (0.93, (0, 0, 0, 1)),
                              (1.0, (scratch, scratch, scratch, 1))])
        links.new(scr.outputs["Fac"], scr_ramp.inputs["Fac"])
        mix = nt.nodes.new("ShaderNodeMixRGB")
        mix.blend_type = 'MIX'
        links.new(scr_ramp.outputs["Color"], mix.inputs["Fac"])
        links.new(color, mix.inputs["Color1"])
        mix.inputs["Color2"].default_value = srgb('#A97A4E')
        color = mix.outputs["Color"]

    links.new(color, bsdf.inputs["Base Color"])

    # roughness varia com o veio (bandas claras mais polidas): 0,45-0,60
    rough_map = nt.nodes.new("ShaderNodeMapRange")
    rough_map.inputs["From Min"].default_value = 0.15
    rough_map.inputs["From Max"].default_value = 0.90
    rough_map.inputs["To Min"].default_value = rough[1]
    rough_map.inputs["To Max"].default_value = rough[0]
    links.new(grain.outputs["Fac"], rough_map.inputs["Value"])
    links.new(rough_map.outputs["Result"], bsdf.inputs["Roughness"])

    # bump: so poros + veio muito raso (Dora: bump 0,1-0,25)
    inv = nt.nodes.new("ShaderNodeMath")
    inv.operation = 'SUBTRACT'
    inv.inputs[0].default_value = 1.0
    links.new(pore.outputs["Fac"], inv.inputs[1])
    bump_pore = nt.nodes.new("ShaderNodeBump")
    bump_pore.inputs["Strength"].default_value = 0.12
    bump_pore.inputs["Distance"].default_value = 0.0006
    links.new(inv.outputs[0], bump_pore.inputs["Height"])
    bump_grain = nt.nodes.new("ShaderNodeBump")
    bump_grain.inputs["Strength"].default_value = 0.10
    bump_grain.inputs["Distance"].default_value = 0.0012
    links.new(grain.outputs["Fac"], bump_grain.inputs["Height"])
    links.new(bump_pore.outputs["Normal"], bump_grain.inputs["Normal"])
    links.new(bump_grain.outputs["Normal"], bsdf.inputs["Normal"])

    _set(bsdf, "Coat Weight", coat)
    _set(bsdf, "Coat Roughness", 0.30)
    _set(bsdf, "Specular IOR Level", specular)
    return mat


def make_panel(name="painel_grafite"):
    """Painel preto powder-coat (Dora §3): grafite neutro #1A1C1E (um passo
    abaixo do #232527 da spec para nao virar cinza sob a chave quente),
    casca-de-laranja fina (Voronoi), sheen quente suave + coat minimo para o
    degrade da luz-chave sem especular definido."""
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = principled(mat)
    links = nt.links
    tex = nt.nodes.new("ShaderNodeTexCoord")
    obj = tex.outputs["Object"]
    # variacao tonal muito sutil (evita chapado digital)
    tone_map = _mapping(nt, obj, (3.0, 3.0, 3.0))
    tone = _node(nt, "ShaderNodeTexNoise", Scale=1.6, Detail=3.0,
                 Roughness=0.6)
    links.new(tone_map.outputs["Vector"], tone.inputs["Vector"])
    tone_ramp = _ramp(nt, [(0.0, (0.94, 0.94, 0.95, 1)),
                           (0.5, (1.0, 1.0, 1.0, 1)),
                           (1.0, (1.06, 1.04, 1.02, 1))])
    links.new(tone.outputs["Fac"], tone_ramp.inputs["Fac"])
    mix = nt.nodes.new("ShaderNodeMixRGB")
    mix.blend_type = 'MULTIPLY'
    mix.inputs["Fac"].default_value = 1.0
    mix.inputs["Color1"].default_value = srgb('#1A1C1E')
    links.new(tone_ramp.outputs["Color"], mix.inputs["Color2"])
    # degrade da placa inclinada: adendo ciclo 4 reduziu o degrade FALSO
    # (era 0.90->1.12, topo +12%: apagava a sombra da testeira e achatava
    # a placa). Agora 0.97->1.03: o degrade vem da chave real (topo em
    # sombra da testeira, meio iluminado, base caindo p/ a faixa).
    sep = nt.nodes.new("ShaderNodeSeparateXYZ")
    links.new(obj, sep.inputs["Vector"])
    zmap = nt.nodes.new("ShaderNodeMapRange")
    zmap.inputs["From Min"].default_value = 0.15
    zmap.inputs["From Max"].default_value = 0.33
    zmap.inputs["To Min"].default_value = 0.97
    zmap.inputs["To Max"].default_value = 1.03
    links.new(sep.outputs["Z"], zmap.inputs["Value"])
    grad = nt.nodes.new("ShaderNodeMixRGB")
    grad.blend_type = 'MULTIPLY'
    grad.inputs["Fac"].default_value = 1.0
    links.new(mix.outputs["Color"], grad.inputs["Color1"])
    links.new(zmap.outputs["Result"], grad.inputs["Color2"])
    # AO de recesso (adendo ciclo 4; ciclo 5 mais fundo/longo): a testeira
    # mal projeta sombra real sobre o painel (geometria aprovada: ela nao
    # avanca sobre a placa), entao a oclusao de contato entra no material
    # — faixa de sombra no topo (fator 0.42 na aresta -> 1.0 a ~40mm
    # abaixo; ciclo 4: 0.58/~32mm) e nas laterais junto as cheeks (0.74
    # na borda; ciclo 4: 0.82). E o que o olho le como "painel recuado
    # sob a testeira"; serigrafia branca ganha contraste, nao perde.
    ao_z = nt.nodes.new("ShaderNodeMapRange")
    ao_z.inputs["From Min"].default_value = 0.277
    ao_z.inputs["From Max"].default_value = 0.317
    ao_z.inputs["To Min"].default_value = 1.0
    ao_z.inputs["To Max"].default_value = 0.42
    links.new(sep.outputs["Z"], ao_z.inputs["Value"])
    xabs = nt.nodes.new("ShaderNodeMath"); xabs.operation = 'ABSOLUTE'
    links.new(sep.outputs["X"], xabs.inputs[0])
    ao_x = nt.nodes.new("ShaderNodeMapRange")
    ao_x.inputs["From Min"].default_value = 0.295
    ao_x.inputs["From Max"].default_value = 0.343
    ao_x.inputs["To Min"].default_value = 1.0
    ao_x.inputs["To Max"].default_value = 0.74
    links.new(xabs.outputs[0], ao_x.inputs["Value"])
    ao_fac = nt.nodes.new("ShaderNodeMath"); ao_fac.operation = 'MULTIPLY'
    links.new(ao_z.outputs["Result"], ao_fac.inputs[0])
    links.new(ao_x.outputs["Result"], ao_fac.inputs[1])
    ao_mix = nt.nodes.new("ShaderNodeMixRGB")
    ao_mix.blend_type = 'MULTIPLY'
    ao_mix.inputs["Fac"].default_value = 1.0
    links.new(grad.outputs["Color"], ao_mix.inputs["Color1"])
    links.new(ao_fac.outputs[0], ao_mix.inputs["Color2"])
    links.new(ao_mix.outputs["Color"], bsdf.inputs["Base Color"])
    bsdf.inputs["Roughness"].default_value = 0.66
    bsdf.inputs["Metallic"].default_value = 0.05
    _set(bsdf, "Specular IOR Level", 0.25)
    _set(bsdf, "Coat Weight", 0.06)
    _set(bsdf, "Coat Roughness", 0.50)
    _set(bsdf, "Sheen Weight", 0.08)
    _set(bsdf, "Sheen Roughness", 0.55)
    _set(bsdf, "Sheen Color", (0.30, 0.20, 0.13, 1))
    # casca de laranja: celulas ~0,3 mm
    vor_map = _mapping(nt, obj, (170.0, 170.0, 170.0))
    vor = nt.nodes.new("ShaderNodeTexVoronoi")
    _set(vor, "Scale", 1.0)
    links.new(vor_map.outputs["Vector"], vor.inputs["Vector"])
    bump = nt.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = 0.05
    bump.inputs["Distance"].default_value = 0.00035
    links.new(vor.outputs["Distance"], bump.inputs["Height"])
    links.new(bump.outputs["Normal"], bsdf.inputs["Normal"])
    return mat


def make_ivory(name, tint='#F2EEE3'):
    """Tecla branca marfim quente (Dora §6): albedo #F2EEE3, variacao sutil
    interna, acetinada. Variantes de tint dao variacao tecla a tecla."""
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = principled(mat)
    links = nt.links
    tex = nt.nodes.new("ShaderNodeTexCoord")
    tone_map = _mapping(nt, tex.outputs["Object"], (14.0, 14.0, 14.0))
    tone = _node(nt, "ShaderNodeTexNoise", Scale=2.0, Detail=3.0,
                 Roughness=0.6)
    links.new(tone_map.outputs["Vector"], tone.inputs["Vector"])
    tone_ramp = _ramp(nt, [(0.0, (0.93, 0.925, 0.92, 1)),
                           (0.55, (1.0, 1.0, 1.0, 1)),
                           (1.0, (1.025, 1.012, 0.99, 1))])
    links.new(tone.outputs["Fac"], tone_ramp.inputs["Fac"])
    mix = nt.nodes.new("ShaderNodeMixRGB")
    mix.blend_type = 'MULTIPLY'
    mix.inputs["Fac"].default_value = 1.0
    mix.inputs["Color1"].default_value = srgb(tint)
    links.new(tone_ramp.outputs["Color"], mix.inputs["Color2"])
    links.new(mix.outputs["Color"], bsdf.inputs["Base Color"])
    bsdf.inputs["Roughness"].default_value = 0.34
    _set(bsdf, "Coat Weight", 0.15)
    _set(bsdf, "Coat Roughness", 0.30)
    _set(bsdf, "Specular IOR Level", 0.5)
    bump = nt.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = 0.05
    bump.inputs["Distance"].default_value = 0.0004
    links.new(tone.outputs["Fac"], bump.inputs["Height"])
    links.new(bump.outputs["Normal"], bsdf.inputs["Normal"])
    return mat


def make_plaque(name="plaqueta_metal_escuro"):
    """Plaqueta em branco (texto por codigo): metal escuro acetinado com
    escovado horizontal fino; o brilho vem da borda/chanfro sob a chave,
    nao de uma chapa cinza fosca (Dora §7)."""
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = principled(mat)
    links = nt.links
    bsdf.inputs["Base Color"].default_value = srgb('#26282B')
    bsdf.inputs["Metallic"].default_value = 0.72
    # ciclo 5: coat um passo acima p/ o glint da aresta superior ler sob
    # a chave menor/mais forte (texto por codigo nao lava: e a borda)
    _set(bsdf, "Coat Weight", 0.16)
    _set(bsdf, "Coat Roughness", 0.28)
    tex = nt.nodes.new("ShaderNodeTexCoord")
    brush_map = _mapping(nt, tex.outputs["Object"], (5.0, 200.0, 200.0))
    brush = _node(nt, "ShaderNodeTexNoise", Scale=1.6, Detail=2.0,
                  Roughness=0.85)
    links.new(brush_map.outputs["Vector"], brush.inputs["Vector"])
    rough_map = nt.nodes.new("ShaderNodeMapRange")
    rough_map.inputs["From Min"].default_value = 0.1
    rough_map.inputs["From Max"].default_value = 0.9
    rough_map.inputs["To Min"].default_value = 0.30
    rough_map.inputs["To Max"].default_value = 0.46
    links.new(brush.outputs["Fac"], rough_map.inputs["Value"])
    links.new(rough_map.outputs["Result"], bsdf.inputs["Roughness"])
    bump = nt.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = 0.06
    bump.inputs["Distance"].default_value = 0.0003
    links.new(brush.outputs["Fac"], bump.inputs["Height"])
    links.new(bump.outputs["Normal"], bsdf.inputs["Normal"])
    return mat


def make_simple(name, color, roughness=0.5, metallic=0.0, coat=0.0,
                coat_rough=0.3, bump_scale=0.0, bump_strength=0.1, specular=0.5):
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    bsdf = principled(mat)
    bsdf.inputs["Base Color"].default_value = color
    bsdf.inputs["Roughness"].default_value = roughness
    bsdf.inputs["Metallic"].default_value = metallic
    _set(bsdf, "Coat Weight", coat)
    _set(bsdf, "Coat Roughness", coat_rough)
    _set(bsdf, "Specular IOR Level", specular)
    if bump_scale:
        nt = mat.node_tree
        tex = nt.nodes.new("ShaderNodeTexCoord")
        noise = nt.nodes.new("ShaderNodeTexNoise")
        _set(noise, "Scale", bump_scale)
        _set(noise, "Detail", 4.0)
        bump = nt.nodes.new("ShaderNodeBump")
        bump.inputs["Strength"].default_value = bump_strength
        bump.inputs["Distance"].default_value = 0.0008
        nt.links.new(tex.outputs["Object"], noise.inputs["Vector"])
        nt.links.new(noise.outputs["Fac"], bump.inputs["Height"])
        nt.links.new(bump.outputs["Normal"], bsdf.inputs["Normal"])
    return mat


def make_backdrop():
    """Estudio radial quente (Dora §8 + adendo ciclo 4 + ciclo 5): poca de
    luz QUENTE #654C34 atras do instrumento, deslocada p/ cima-ESQUERDA
    (x=0.44/y=0.60 da janela — mesma origem percebida da chave; ciclo 4:
    #5C4736 em 0.485/0.56, modesta demais) -> bordas #2A2018, calculado
    em coordenadas de janela p/ nao depender da assimetria da luz
    (ciclo 2: esquerda #322418, direita #16110C). Emissao dominante p/
    o gradiente ler nas bordas; difuso minoritario preserva sombra de
    contato. A franja visivel (topo/laterais) le como halo de estudio
    atras da testeira/cheek esquerda e cai p/ o canto inf-direito."""
    mat = bpy.data.materials.new("fundo_estudio")
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = principled(mat)
    bsdf.inputs["Roughness"].default_value = 0.96
    tex = nt.nodes.new("ShaderNodeTexCoord")
    sep = nt.nodes.new("ShaderNodeSeparateXYZ")
    nt.links.new(tex.outputs["Window"], sep.inputs["Vector"])
    # dx = x-0.44 ; dy = (y-0.60)*0.64 (corrige aspecto 1280x824)
    dx = nt.nodes.new("ShaderNodeMath"); dx.operation = 'SUBTRACT'
    dx.inputs[1].default_value = 0.44
    nt.links.new(sep.outputs["X"], dx.inputs[0])
    dy0 = nt.nodes.new("ShaderNodeMath"); dy0.operation = 'SUBTRACT'
    dy0.inputs[1].default_value = 0.60
    nt.links.new(sep.outputs["Y"], dy0.inputs[0])
    dy = nt.nodes.new("ShaderNodeMath"); dy.operation = 'MULTIPLY'
    dy.inputs[1].default_value = 0.64
    nt.links.new(dy0.outputs[0], dy.inputs[0])
    comb = nt.nodes.new("ShaderNodeCombineXYZ")
    nt.links.new(dx.outputs[0], comb.inputs[0])
    nt.links.new(dy.outputs[0], comb.inputs[1])
    length = nt.nodes.new("ShaderNodeVectorMath")
    length.operation = 'LENGTH'
    nt.links.new(comb.outputs["Vector"], length.inputs[0])
    ramp = nt.nodes.new("ShaderNodeValToRGB")
    # ciclo 5: centro mais quente/claro e queda mais longa (parada do
    # meio 0.30->0.34); a vinheta de 24% do compositor fecha os cantos
    ramp.color_ramp.elements[0].position = 0.0
    ramp.color_ramp.elements[0].color = srgb('#654C34')
    ramp.color_ramp.elements[1].position = 0.66
    ramp.color_ramp.elements[1].color = srgb('#2A2018')
    _e = ramp.color_ramp.elements.new(0.34)
    _e.color = srgb('#4E3B2C')
    nt.links.new(length.outputs["Value"], ramp.inputs["Fac"])
    nt.links.new(ramp.outputs["Color"], bsdf.inputs["Base Color"])
    emis = nt.nodes.new("ShaderNodeEmission")
    emis.inputs["Strength"].default_value = 1.0
    nt.links.new(ramp.outputs["Color"], emis.inputs["Color"])
    mixsh = nt.nodes.new("ShaderNodeMixShader")
    mixsh.inputs["Fac"].default_value = 0.88
    out = nt.nodes["Material Output"]
    nt.links.new(bsdf.outputs[0], mixsh.inputs[1])
    nt.links.new(emis.outputs[0], mixsh.inputs[2])
    nt.links.new(mixsh.outputs[0], out.inputs["Surface"])
    return mat


# ---------------------------------------------------------------- geometria


def add_box(name, center, size, mat, basis=IDENT_BASIS, bevel=0.0, bevel_seg=2):
    """Caixa com vértices em coordenadas de mundo (origem do objeto = 0,0,0),
    para o veio procedural ficar contínuo entre peças."""
    hx, hy, hz = size[0] / 2, size[1] / 2, size[2] / 2
    corners = [Vector((sx * hx, sy * hy, sz * hz))
               for sz in (-1, 1) for sy in (-1, 1) for sx in (-1, 1)]
    verts = [tuple(center + basis @ c) for c in corners]
    faces = [(0, 1, 3, 2), (4, 6, 7, 5), (0, 4, 5, 1),
             (2, 3, 7, 6), (0, 2, 6, 4), (1, 5, 7, 3)]
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    obj = bpy.data.objects.new(name, mesh)
    bpy.context.collection.objects.link(obj)
    if mat:
        mesh.materials.append(mat)
    if bevel > 0:
        mod = obj.modifiers.new("chanfro", 'BEVEL')
        mod.width = bevel
        mod.segments = bevel_seg
        mod.limit_method = 'ANGLE'
    return obj


def add_cylinder(name, center, radius, depth, mat, basis=IDENT_BASIS,
                 vertices=28):
    bpy.ops.mesh.primitive_cylinder_add(vertices=vertices, radius=radius,
                                        depth=depth, location=center)
    obj = bpy.context.active_object
    obj.name = name
    obj.rotation_euler = basis.to_quaternion().to_euler()
    if mat:
        obj.data.materials.append(mat)
    for poly in obj.data.polygons:
        poly.use_smooth = True
    return obj


def add_torus(name, center, major, minor, mat):
    """Aro metalico deitado (jack): anel definido sem domo."""
    bpy.ops.mesh.primitive_torus_add(major_radius=major, minor_radius=minor,
                                     major_segments=36, minor_segments=10,
                                     location=center)
    obj = bpy.context.active_object
    obj.name = name
    if mat:
        obj.data.materials.append(mat)
    for poly in obj.data.polygons:
        poly.use_smooth = True
    return obj


def add_screw(name, center, basis, mat, radius=0.0028):
    return add_cylinder(name, center, radius, 0.0016, mat, basis, vertices=20)


def add_wedge_x(name, x0f, x1f, x0b, x1b, y0, y1, z0, z1, mat, bevel=0.0):
    """Caixa em cunha: largura em x diferente na frente (y0) e no fundo (y1)."""
    verts = [(x0f, y0, z0), (x1f, y0, z0), (x1b, y1, z0), (x0b, y1, z0),
             (x0f, y0, z1), (x1f, y0, z1), (x1b, y1, z1), (x0b, y1, z1)]
    faces = [(0, 3, 2, 1), (4, 5, 6, 7), (0, 1, 5, 4),
             (2, 3, 7, 6), (0, 4, 7, 3), (1, 2, 6, 5)]
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    obj = bpy.data.objects.new(name, mesh)
    bpy.context.collection.objects.link(obj)
    if mat:
        mesh.materials.append(mat)
    if bevel > 0:
        mod = obj.modifiers.new("chanfro", 'BEVEL')
        mod.width = bevel
        mod.segments = 2
        mod.limit_method = 'ANGLE'
    return obj


def add_cheek(side, mat, edge_mat=None, inner_mat=None):
    """Lateral de madeira: perfil clássico extrudado, com taper (a face interna
    acompanha a largura do painel atrás e a do teclado na frente)."""
    # (y, z, meia-largura interna)
    # degrau classico: bloco frontal baixo -> ressalto junto a faixa ->
    # subida ao lado do painel -> testeira; base recuada (estudio embaixo)
    profile = [
        (0.014, 0.062, KB_HALF),
        (0.014, 0.108, KB_HALF),          # bloco frontal
        (0.170, 0.114, 0.3358),           # patamar ao lado do teclado
        (0.198, 0.116, KB_BACK_HALF),
        (0.210, 0.138, 0.3395),           # DEGRAU junto a faixa
        (0.252, 0.146, 0.3395),           # ressalto da faixa
        (0.272, 0.178, PANEL_HALF),       # DEGRAU p/ o painel
        (0.330, 0.302, PANEL_HALF),       # subida inclinada ao lado do painel
        (0.355, 0.322, PANEL_HALF),
        (0.390, 0.326, PANEL_HALF),
        (0.398, 0.062, PANEL_HALF),
    ]
    n = len(profile)
    verts = []
    for y, z, half in profile:      # face interna
        verts.append((side * half, y, z))
    for y, z, half in profile:      # face externa
        verts.append((side * (half + CHEEK_T), y, z))
    faces = []
    inner = tuple(range(n - 1, -1, -1)) if side > 0 else tuple(range(n))
    outer = tuple(range(n, 2 * n)) if side > 0 else tuple(range(2 * n - 1, n - 1, -1))
    faces += [inner, outer]
    for i in range(n):
        j = (i + 1) % n
        quad = (i, j, n + j, n + i)
        faces.append(quad if side > 0 else quad[::-1])
    mesh = bpy.data.meshes.new("cheek")
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    obj = bpy.data.objects.new("cheek_%s" % ("dir" if side > 0 else "esq"), mesh)
    bpy.context.collection.objects.link(obj)
    # indices: 0=face interna, 1=face externa, 2=tiras do perfil.
    # Luzia: face interna escura propria (mata o remendo claro ao lado da
    # faixa) e tiras do perfil = topo de veio, bem mais escuro.
    mesh.materials.append(inner_mat if inner_mat is not None else mat)
    mesh.materials.append(mat)
    mesh.materials.append(edge_mat if edge_mat is not None else mat)
    for i, poly in enumerate(mesh.polygons):
        poly.material_index = i if i < 2 else 2
    mod = obj.modifiers.new("chanfro", 'BEVEL')
    mod.width = 0.0020
    mod.segments = 2
    mod.limit_method = 'ANGLE'
    mod.angle_limit = math.radians(35)
    return obj


def add_backdrop(mat):
    """Piso + parede com curva (ciclorama), extrudado na largura."""
    profile = [(-1.70, 0.0), (0.42, 0.0)]
    for i in range(1, 9):  # curva de transição piso -> parede
        t = i / 8.0
        ang = t * math.pi / 2
        profile.append((0.42 + 0.34 * math.sin(ang), 0.34 * (1 - math.cos(ang))))
    profile.append((0.76, 1.70))
    verts, faces = [], []
    for y, z in profile:
        verts += [(-2.4, y, z), (2.4, y, z)]
    for i in range(len(profile) - 1):
        a, b = 2 * i, 2 * i + 1
        faces.append((a, b, b + 2, a + 2))
    mesh = bpy.data.meshes.new("ciclorama")
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    obj = bpy.data.objects.new("ciclorama", mesh)
    bpy.context.collection.objects.link(obj)
    mesh.materials.append(mat)
    for poly in mesh.polygons:
        poly.use_smooth = True
    return obj


WHITE_KEYS = []  # preenchida em build(); bounce do teclado so nelas


def add_black_key(name, cx, white_w, mat_top, mat_front):
    """Preta (ciclo 3): base 60% do passo, topo 56% (Dora 49-56%; ciclo 2
    media 42-44% no topo e terminava em ponta de pa). Laterais afinam
    pouco (chanfro 1,5-2mm), frente quase vertical com chanfro curto
    (sem alargamento/ponta), topo inclinado c/ fio de luz do especular.
    Fundo em y=0.183: topo traseiro projeta ABAIXO da borda da faixa.
    Comprimento 0.109 = 61% do visivel da branca (Dora 60-65%)."""
    hb, ht = white_w * 0.60 / 2, white_w * 0.56 / 2
    y_back, y_front_b, y_front_t = 0.183, 0.074, 0.0785
    z_bot, z_top_b, z_top_f = 0.116, 0.141, 0.1375
    verts = [(cx - hb, y_front_b, z_bot), (cx + hb, y_front_b, z_bot),
             (cx + hb, y_back, z_bot), (cx - hb, y_back, z_bot),
             (cx - ht, y_front_t, z_top_f), (cx + ht, y_front_t, z_top_f),
             (cx + ht, y_back - 0.003, z_top_b), (cx - ht, y_back - 0.003, z_top_b)]
    # fundo, topo, frente(1), tras, esq, dir
    faces = [(0, 3, 2, 1), (4, 5, 6, 7), (0, 1, 5, 4),
             (2, 3, 7, 6), (0, 4, 7, 3), (1, 2, 6, 5)]
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    obj = bpy.data.objects.new(name, mesh)
    bpy.context.collection.objects.link(obj)
    mesh.materials.append(mat_top)
    mesh.materials.append(mat_front)
    for i, poly in enumerate(mesh.polygons):
        poly.material_index = 1 if i == 2 else 0
    mod = obj.modifiers.new("chanfro", 'BEVEL')
    mod.width = 0.0016
    mod.segments = 3
    mod.limit_method = 'ANGLE'
    mod.angle_limit = math.radians(35)
    return obj


# ---------------------------------------------------------------- construção


def build(mats):
    wood_x, wood_y, wood_dark = mats["wood_x"], mats["wood_y"], mats["wood_dark"]
    wood_inner = mats.get("wood_inner", wood_y)
    panel_m, ebony = mats["panel"], mats["ebony"]
    ivory_vars = mats["ivory"] if isinstance(mats["ivory"], list) else [mats["ivory"]]
    plaque_m, metal, dark_m = mats["plaque"], mats["metal"], mats["dark"]
    divider_m, felt_m, bed_m = mats["divider"], mats["felt"], mats["bed"]

    # --- carcaça / preenchimentos (evita vãos entre peças) ---
    add_box("carcaca", Vector((0, 0.230, 0.070)), (0.672, 0.36, 0.060), mats["carcaca"])
    # plinto recuado e escuro sob o labio: sombra de contato, nao tabua
    add_box("plinto", Vector((0, 0.11, 0.030)), (0.66, 0.30, 0.060), dark_m)
    # costas atrás do painel
    add_box("costas", panel_point(0, PANEL_H / 2, -0.045),
            (0.688, PANEL_H + 0.02, 0.060), wood_dark, PANEL_BASIS)

    # --- laterais, testeira, lábio frontal ---
    add_cheek(-1, wood_y, wood_y, inner_mat=wood_inner)
    add_cheek(+1, wood_y, wood_y, inner_mat=wood_inner)
    # testeira enxuta (ciclo 3): face 26mm, topo raso que pega luz
    # sem virar prateleira; estudio visivel acima (Severa: 11,6% -> alvo 7,7)
    add_box("testeira", Vector((0, 0.372, 0.328)), (0.716, 0.024, 0.026),
            wood_x, bevel=0.003, bevel_seg=3)
    for sx in (-0.30, 0.0, 0.30):  # parafusos escuros e pequenos (Dora)
        add_screw("paraf_testeira", Vector((sx, 0.3592, 0.328)),
                  basis_matrix(PU, Vector((0, 0, 1)), Vector((0, -1, 0))),
                  mats["screw"], radius=0.0020)
    # labio enxuto de 24mm recuado (Severa: 6,7% -> alvo Dora 2,9; contrato
    # manda a frente das brancas em y702, entao enxuga-se a face e o plinto)
    add_box("labio_frontal", Vector((0, 0.030, 0.084)), (0.706, 0.022, 0.024),
            mats["wood_lip"], bevel=0.003, bevel_seg=3)

    # --- painel preto limpo + divisórias sutis + parafusos ---
    add_box("painel", panel_point(0, PANEL_H / 2 - 0.008, -0.010),
            (0.686, PANEL_H + 0.030, 0.020), panel_m, PANEL_BASIS, bevel=0.0015)
    for cena_x in (228.4, 479.1, 773.2, 1023.9, 1162.6):
        u = (cena_x - 640.0) / 1136.0 * (2 * PANEL_HALF)
        add_box("divisoria", panel_point(u, PANEL_H / 2, 0.0004),
                (0.0011, PANEL_H - 0.018, 0.0008), divider_m, PANEL_BASIS)
    for su in (-1, 1):
        for v in (0.012, PANEL_H - 0.012):
            add_screw("paraf_painel", panel_point(su * (PANEL_HALF - 0.011), v, 0.0006),
                      PANEL_BASIS, metal, radius=0.0024)
    # trilhos laterais de aluminio do chassi (Dora §1.2): a aresta clara
    # subindo inclinada vende o plano do painel sem tocar no grid reto
    for su in (-1, 1):
        add_box("trilho_painel", panel_point(su * (PANEL_HALF + 0.0035),
                                             PANEL_H / 2, -0.001),
                (0.005, PANEL_H + 0.006, 0.006), mats["jack_metal"],
                PANEL_BASIS, bevel=0.0012)

    # --- faixa de madeira + plaqueta metálica em branco (texto é por código) ---
    add_box("faixa", band_point(0, BAND_LEN / 2, -0.009),
            (0.684, BAND_LEN + 0.012, 0.018), wood_x, BAND_BASIS, bevel=0.002)
    # fio de luz na aresta frontal da faixa + sombra macia curta logo
    # abaixo dela, sobre o feltro (sem engolir o topo das pretas)
    add_box("faixa_aresta", band_point(0, 0.002, 0.0008),
            (0.684, 0.005, 0.0016), wood_x, BAND_BASIS, bevel=0.0008)
    plaque_u = (1060 - 640.0) / 1136.0 * (2 * PANEL_HALF)
    plaque_s = (1 - 0.60) * BAND_LEN + 0.005
    # plaqueta (ciclo 3): SEM sombra-placa dura; peca levantada 0,8mm da
    # faixa projeta sombra real curta/macia da chave (sem placa falsa)
    # 0.105 x 0.055 na faixa projeta ~2,1:1 na cena (antes 1,64:1)
    add_box("plaqueta", band_point(plaque_u, plaque_s, 0.0032),
            (0.105, 0.055, 0.0048), plaque_m, BAND_BASIS, bevel=0.0035, bevel_seg=3)
    for du in (-0.047, 0.047):
        for ds in (-0.021, 0.021):
            add_screw("paraf_plaqueta",
                      band_point(plaque_u + du, plaque_s + ds, 0.0054),
                      BAND_BASIS, metal, radius=0.0016)

    # --- teclado: leito, feltro, 26 brancas + 18 pretas (F a C) ---
    keys_x0 = -KB_HALF + LEFT_W + 0.002
    keys_x1 = KB_HALF - 0.001
    keys_w = keys_x1 - keys_x0
    kb_y0, kb_y1 = KB_FRONT_Y + 0.002, KB_FRONT_Y + KB_DEPTH + 0.003
    add_wedge_x("leito_teclado", keys_x0 - 0.002, keys_x1 + 0.002,
                (keys_x0 - 0.002) * KB_BACK_HALF / KB_HALF,
                (keys_x1 + 0.002) * KB_BACK_HALF / KB_HALF,
                kb_y0, kb_y1, 0.087, 0.100, bed_m)
    # feltro/sombra FINA atras das pretas (ciclo 3: 10mm, nao engole o
    # topo das pretas nem vira faixa preta larga)
    add_box("feltro", Vector(((keys_x0 + keys_x1) / 2, 0.193, KEY_TOP_Z + 0.0006)),
            (keys_w, 0.010, 0.0012), felt_m)
    # fundo quente atras das frentes das brancas: o vao entre frentes le
    # sombra macia, nao risco preto atravessando a frente (Severa P0-5)
    add_box("fundo_frentes", Vector(((keys_x0 + keys_x1) / 2, 0.027, 0.104)),
            (keys_w, 0.004, 0.034), mats["front_shadow"])
    white_w = keys_w / 26.0
    WHITE_KEYS.clear()
    notes = ['F', 'G', 'A', 'B', 'C', 'D', 'E']
    n_black = 0
    for i in range(26):
        cx = keys_x0 + (i + 0.5) * white_w
        # variacao tecla a tecla: 6 amareladas espalhadas (Dora 5-8)
        ivory = (ivory_vars[3] if i in (2, 7, 11, 16, 20, 24)
                 else ivory_vars[(i * 7 + 3) % 3])
        WHITE_KEYS.append(add_box("tecla_branca_%02d" % i,
                Vector((cx, KB_FRONT_Y + KB_DEPTH / 2, (0.102 + KEY_TOP_Z) / 2)),
                (white_w - 0.0009, KB_DEPTH, KEY_TOP_Z - 0.102),
                ivory, bevel=0.0011, bevel_seg=2))
        # labio frontal: face que desce abaixo do topo, em sombra
        WHITE_KEYS.append(add_box("tecla_branca_labio_%02d" % i,
                Vector((cx, KB_FRONT_Y + 0.0042, (0.092 + KEY_TOP_Z - 0.0008) / 2)),
                (white_w - 0.0009, 0.010, KEY_TOP_Z - 0.0008 - 0.092),
                ivory, bevel=0.0009, bevel_seg=2))
        note = notes[i % 7]
        if note in 'FGACD' and i < 25:
            bx = keys_x0 + (i + 1) * white_w
            add_black_key("tecla_preta_%02d" % n_black, bx, white_w,
                          ebony, mats["ebony_front"])
            n_black += 1
    assert n_black == 18, n_black

    # --- painel esquerdo: fendas das rodas + jacks GLIDE/DECAY ---
    left_x0, left_x1 = -KB_HALF, -KB_HALF + LEFT_W
    add_wedge_x("painel_esq", left_x0, left_x1, -KB_BACK_HALF,
                -KB_BACK_HALF + LEFT_W * KB_BACK_HALF / KB_HALF,
                KB_FRONT_Y, KB_FRONT_Y + KB_DEPTH, 0.098, 0.118,
                panel_m, bevel=0.0015)
    for cena_x in (126, 182):  # centros das fendas no contrato
        fx = (cena_x - 72.0) / 137.0
        slot_len = (647 - 538) / 215.0 * KB_VIS
        cy = KB_FRONT_Y + KB_VIS - ((538 + 647) / 2 - 8 - 487) / 215.0 * KB_VIS
        cx = (left_x0 + fx * LEFT_W) * half_at(cy) / KB_HALF
        # fenda SEM moldura-trilho (ciclo 4, Severa: bezel proeminente +
        # vazios laterais = lagarta em vitrine). A placa e solida (topo
        # z=0.118): a abertura e um vazio escuro RENTE de 11mm
        # (~19,3px cena; face da roda da Vera ~13,5px = ~70% da largura,
        # faixa pedida 65-75%), com borda-sombra de 0,6mm (recesso, nao
        # trilho: rente, escura, sem pegar luz) e cantos chanfrados.
        # Extremidades escuras: a roda afunda/some no alfa do sprite.
        add_box("fenda_sombra", Vector((cx, cy, 0.11815)),
                (0.0122, slot_len + 0.0012, 0.0007), mats["slot_wall"],
                bevel=0.0012)
        add_box("fenda_fundo", Vector((cx, cy, 0.11835)),
                (0.0110, slot_len, 0.0007), mats["slot"], bevel=0.0012)
        # fio de luz minimo na parede interna esquerda (0,4mm, rente):
        # profundidade sem virar trilho
        add_box("fenda_fio_luz", Vector((cx - 0.0051, cy, 0.11845)),
                (0.0004, slot_len - 0.006, 0.0005), mats["slot_frame"])
    for cena_y in (497, 528):  # jacks GLIDE / DECAY (projeta 513/544)
        fy = (cena_y - 487) / 215.0
        cy = KB_FRONT_Y + KB_VIS - fy * KB_VIS
        cx = (left_x0 + (96 - 72) / 137.0 * LEFT_W) * half_at(cy) / KB_HALF
        # jack MENOR c/ aro definido (ciclo 4, Severa: olhos ovais
        # pretos sem aro legivel). Dora §1.5: anel O11-13/furo O6,5 --
        # ciclo 3 estava na spec mas lia olho (arruela escura O13,6 +
        # furo preto grande, aro fino e escuro). Agora: arruela
        # METALICA rente O10,4, aro toroidal claro O~9,9, furo O5,4
        # rebaixado. Oval residual = perspectiva da placa horizontal.
        add_cylinder("jack_arruela", Vector((cx, cy, 0.11825)), 0.0052, 0.0007,
                     mats["jack_rim"], basis=IDENT_BASIS, vertices=36)
        add_cylinder("jack_furo", Vector((cx, cy, 0.11845)), 0.0027, 0.0012,
                     mats["slot"], basis=IDENT_BASIS, vertices=28)
        add_torus("jack_anel", Vector((cx, cy, 0.11875)), 0.0041, 0.00085,
                  mats["jack_rim"])
    for dx, dy in ((0.006, 0.008), (LEFT_W - 0.006, 0.008),
                   (0.006, KB_DEPTH - 0.008), (LEFT_W - 0.006, KB_DEPTH - 0.008)):
        add_screw("paraf_esq", Vector(((left_x0 + dx) * half_at(KB_FRONT_Y + dy) / KB_HALF,
                                       KB_FRONT_Y + dy, 0.1184)),
                  IDENT_BASIS, metal, radius=0.0020)

    add_backdrop(mats["backdrop"])


# ---------------------------------------------------------------- luz/câmera


def look_at(obj, target):
    direction = Vector(target) - obj.location
    obj.rotation_euler = direction.to_track_quat('-Z', 'Y').to_euler()


def add_area(name, location, target, energy, color, size, size_y):
    data = bpy.data.lights.new(name, 'AREA')
    data.energy = energy
    data.color = color
    data.shape = 'RECTANGLE'
    data.size, data.size_y = size, size_y
    obj = bpy.data.objects.new(name, data)
    bpy.context.collection.objects.link(obj)
    obj.location = location
    look_at(obj, target)
    return obj


def setup_lights():
    """LUZ UNICA DO MR. M — CICLO 5 (Gabriel: "iluminacao bonita, ainda
    modesta; cabe deixar mais visivel e artistica"). Vera: casar os
    switches nisto; knobs/MODE aprovados NAO mudam — a direcao da chave
    e a MESMA do ciclo 4 adendo, so o contraste subiu.

    FONTE DEFINIDA: UMA chave quente de estudio anos 70, softbox PEQUENO
    acima-frente-ESQUERDA, posicao (-1.05,-0.45,1.35)m -> alvo
    (0,0.18,0.16) (identica ao ciclo 4); tamanho 0.24x0.16m (ciclo 4:
    0.30x0.20 — penumbra ainda larga); cor linear (1.0,0.64,0.38)
    ~3300K (um passo mais quente); energia 52 = 1.00 (ciclo 4: 46).
    SOMBRAS: curtas e DEFINIDAS (borda legivel, penumbra ~1/4 do
    comprimento), caindo p/ BAIXO e p/ DIREITA — vetor na tela
    ~(+0.45,+1.0): sombra de knob/rocker deslocada ~25-35% do diametro
    p/ baixo-direita, nucleo de contato bem escuro encostado na base,
    quadrante SUP-ESQUERDO com destaque, inf-direito em sombra funda.

    Apoios: faixa de topo alinhada a chave, mais estreita/forte
    10 = 0.19, 0.75x0.12m (fio de luz legivel no topo da testeira e na
    aresta superior da faixa, como no mockup); RIM frio sutil atras-
    direita 4 = 0.08, cor (0.72,0.82,1.0), 0.55x0.12m em
    (1.50,0.70,1.55) — nao alcanca a frente do painel (vem de tras),
    so desenha a aresta da cheek/testeira direita e separa o gabinete
    do fundo; Vera: nos switches, no maximo um fio frio de 1px na
    aresta sup-direita, nada de segunda sombra. Preenchimento frio a
    direita 0.9 = 0.02; mundo 0.20 -> 0.13 (sombra vira sombra: sob
    testeira, sob faixa, entre teclas, fendas, juncoes das cheeks).
    Bounce do teclado 68 -> 56 (a chave mais forte ja levanta o
    marfim), mesma posicao/cor da chave.
    AgX, exposicao 0 (contraste vem de direcao/ambiente/vinheta 24%,
    nao de curva nova sobre cor aprovada)."""
    add_area("luz_chave", (-1.05, -0.45, 1.35), (0, 0.18, 0.16),
             52.0, (1.0, 0.64, 0.38), 0.24, 0.16)
    add_area("luz_preenchimento", (0.95, -0.85, 0.65), (0, 0.18, 0.16),
             0.9, (0.78, 0.85, 1.0), 1.0, 0.7)
    add_area("luz_topo", (-0.45, -0.05, 1.60), (0, 0.30, 0.28),
             10.0, (1.0, 0.70, 0.44), 0.75, 0.12)
    add_area("luz_rim", (1.50, 0.70, 1.55), (0, 0.30, 0.18),
             4.0, (0.72, 0.82, 1.0), 0.55, 0.12)
    # bounce de estudio SO nas teclas brancas (light linking): levanta o
    # marfim p/ o creme do mockup sem lavar painel/faixa. Vera: sprites de
    # tecla pressionada devem assumir brancas ~#F0D9BC renderizadas.
    bounce = add_area("luz_teclado", (-0.35, -0.65, 0.85), (0, 0.10, 0.12),
                      56.0, (1.0, 0.64, 0.38), 0.90, 0.35)
    try:
        coll = bpy.data.collections.new("teclas_brancas")
        bpy.context.scene.collection.children.link(coll)
        for obj in WHITE_KEYS:
            coll.objects.link(obj)
        bounce.light_linking.receiver_collection = coll
    except Exception as exc:
        print("AVISO: light linking indisponivel:", exc)
    world = bpy.data.worlds.new("mundo")
    world.use_nodes = True
    bg = world.node_tree.nodes["Background"]
    bg.inputs["Color"].default_value = (0.030, 0.024, 0.020, 1)
    bg.inputs["Strength"].default_value = 0.13
    bpy.context.scene.world = world

def anchor_points():
    """Pontos 3D correspondentes aos âncoras do contrato (para o log)."""
    keys_x0 = -KB_HALF + LEFT_W + 0.002
    pts = {
        "painel_TL": panel_point(-PANEL_HALF, PANEL_H),
        "painel_TR": panel_point(PANEL_HALF, PANEL_H),
        "painel_BL": panel_point(-PANEL_HALF, 0),
        "painel_BR": panel_point(PANEL_HALF, 0),
        "teclado_fundo_esq": Vector((keys_x0, BAND_FRONT_Y, KEY_TOP_Z)),
        "teclado_frente_esq": Vector((keys_x0, KB_FRONT_Y, KEY_TOP_Z)),
        "teclado_frente_dir": Vector((KB_HALF - 0.001, KB_FRONT_Y, KEY_TOP_Z)),
        "esq_TL": Vector((-KB_BACK_HALF, BAND_FRONT_Y, 0.118)),
        "esq_BL": Vector((-KB_HALF, KB_FRONT_Y, 0.118)),
        "plaqueta_centro": band_point((1060 - 640.0) / 1136.0 * (2 * PANEL_HALF),
                                      (1 - 0.60) * BAND_LEN, 0.0045),
    }
    for name, cena_x in (("fenda_pitch", 126), ("fenda_mod", 182)):
        cy = KB_FRONT_Y + KB_VIS - ((538 + 647) / 2 - 8 - 487) / 215.0 * KB_VIS
        cx = (-KB_HALF + (cena_x - 72.0) / 137.0 * LEFT_W) * half_at(cy) / KB_HALF
        pts[name] = Vector((cx, cy, 0.118))
    for name, cena_y in (("jack_glide", 513), ("jack_decay", 544)):
        cy = KB_FRONT_Y + KB_VIS - (cena_y - 487) / 215.0 * KB_VIS
        cx = (-KB_HALF + (96 - 72) / 137.0 * LEFT_W) * half_at(cy) / KB_HALF
        pts[name] = Vector((cx, cy, 0.120))
    return pts


def project(scene, cam, point):
    ndc = world_to_camera_view(scene, cam, point)
    return Vector((ndc.x * SCENE_W, (1.0 - ndc.y) * SCENE_H))


def setup_camera(scene):
    data = bpy.data.cameras.new("camera")
    data.lens = FOCAL_MM
    data.sensor_width = 36.0
    data.clip_start, data.clip_end = 0.1, 30.0
    cam = bpy.data.objects.new("camera", data)
    bpy.context.collection.objects.link(cam)
    scene.camera = cam

    dist = CAM_DIST0
    direction = Vector((0, -math.cos(ELEVATION), math.sin(ELEVATION)))
    pts = anchor_points()
    for _ in range(6):  # auto-calibração: painel no retângulo do contrato
        cam.location = CAM_TARGET + direction * dist
        look_at(cam, CAM_TARGET)
        bpy.context.view_layer.update()
        tl = project(scene, cam, pts["painel_TL"])
        tr = project(scene, cam, pts["painel_TR"])
        bl = project(scene, cam, pts["painel_BL"])
        br = project(scene, cam, pts["painel_BR"])
        center = (tl + tr + bl + br) / 4
        width = ((tr.x - tl.x) + (br.x - bl.x)) / 2
        target_center = Vector(((72 + 1208) / 2, (78 + 367) / 2))
        data.shift_x += (center.x - target_center.x) / SCENE_W
        data.shift_y -= (center.y - target_center.y) / SCENE_H
        dist *= width / 1136.0
    cam.location = CAM_TARGET + direction * dist
    look_at(cam, CAM_TARGET)
    bpy.context.view_layer.update()
    print("CAMERA pos=%s dist=%.3f elev=%.1f focal=%.0f shift=(%.4f,%.4f)"
          % (tuple(round(v, 3) for v in cam.location), dist,
             math.degrees(ELEVATION), FOCAL_MM, data.shift_x, data.shift_y))
    print("ANCORAS (cena 1280x824): nome projetado -> alvo (delta)")
    for name, point in pts.items():
        p = project(scene, cam, point)
        tx, ty = TARGETS[name]
        print("  %-20s (%7.1f,%7.1f) -> (%4d,%4d)  d=(%+.1f,%+.1f)"
              % (name, p.x, p.y, tx, ty, p.x - tx, p.y - ty))
    return cam


def setup_compositor(scene):
    """Vinheta suave por cima do render (reforça o fundo de estúdio)."""
    try:
        scene.use_nodes = True
        nt = scene.node_tree
        nt.nodes.clear()
        rl = nt.nodes.new("CompositorNodeRLayers")
        mask = nt.nodes.new("CompositorNodeEllipseMask")
        mask.x, mask.y, mask.width, mask.height = 0.5, 0.52, 0.99, 0.94
        blur = nt.nodes.new("CompositorNodeBlur")
        blur.size_x, blur.size_y = 300, 300
        invert = nt.nodes.new("CompositorNodeInvert")
        scale = nt.nodes.new("CompositorNodeMath")
        scale.operation = 'MULTIPLY'
        # ciclo 5: 22% -> 24% (teto da faixa Dora 15-25%): cantos
        # fecham, poca quente do radial segura o instrumento
        scale.inputs[1].default_value = 0.24
        sub = nt.nodes.new("CompositorNodeMath")
        sub.operation = 'SUBTRACT'
        sub.inputs[0].default_value = 1.0
        mix = nt.nodes.new("CompositorNodeMixRGB")
        mix.blend_type = 'MULTIPLY'
        mix.inputs["Fac"].default_value = 1.0
        comp = nt.nodes.new("CompositorNodeComposite")
        links = nt.links
        links.new(mask.outputs[0], blur.inputs[0])
        links.new(blur.outputs[0], invert.inputs[0])
        links.new(invert.outputs[0], scale.inputs[0])
        links.new(scale.outputs[0], sub.inputs[1])
        links.new(rl.outputs[0], mix.inputs[1])
        links.new(sub.outputs[0], mix.inputs[2])
        links.new(mix.outputs[0], comp.inputs[0])
    except Exception as exc:  # vinheta é enfeite; nunca derruba o render
        print("AVISO: compositor/vinheta desativado:", exc)
        scene.use_nodes = False


# ---------------------------------------------------------------- principal


def main():
    argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
    parser = argparse.ArgumentParser()
    parser.add_argument("--out", default="assets/fundo.png")
    parser.add_argument("--width", type=int, default=2560)
    parser.add_argument("--samples", type=int, default=144)
    parser.add_argument("--threshold", type=float, default=0.01)
    args = parser.parse_args(argv)

    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene = bpy.context.scene

    mats = {
        # nogueira: veio ao longo de X (testeira/faixa/labio) e de Y (cheeks)
        "wood_x": make_wood("nogueira_x", axis='x', warp_amp=0.035,
                            distortion=0.08),  # ciclo 4: veio calmo, sem ondas
        "wood_y": make_wood("nogueira_y", axis='y', offset=(0.37, 0.11, 0.53),
                            palette=('#2A170C', '#422712', '#65401F',
                                     '#724824', '#80522C')),
        # face interna das cheeks: mesma madeira em sombra, sem remendo claro
        "wood_inner": make_wood("nogueira_interna", axis='y',
                                offset=(0.61, 0.23, 0.07),
                                palette=('#221206', '#36200F', '#54331A',
                                         '#603C20', '#6C4626'),
                                rough=(0.68, 0.80), coat=0.0, scratch=0.0, specular=0.12),
        # tiras do perfil/carcaca/costas: topo de veio, escuro e mais fosco
        "wood_dark": make_wood("nogueira_escura", axis='y',
                               offset=(0.19, 0.47, 0.83),
                               palette=('#261409', '#36200F', '#4C2D15',
                                        '#58371C', '#644222'),
                               rough=(0.58, 0.70), coat=0.05, scratch=0.12, specular=0.25),
        "panel": make_panel(),
        # marfim com variacao tecla a tecla (1 em 4 levemente amarelada)
        "ivory": [make_ivory("marfim_a", '#F7E8D2'),
                  make_ivory("marfim_b", '#F2E0C4'),
                  make_ivory("marfim_c", '#FAEEDC'),
                  make_ivory("marfim_d", '#EFD9AE')],
        # preta: topo com especular quente, frente quase preta (sem marrom)
        # ciclo 4 (Severa P1): topo morto #140F0A -> fio de luz/especular
        # quente (rough/coat mais fechados); frente marrom #2F2012 ->
        # albedo mais frio/escuro e fosco (menos bounce quente difuso)
        "ebony": make_simple("tecla_preta", srgb('#17171A'),
                             roughness=0.14, coat=0.55, coat_rough=0.22, specular=0.70),
        "ebony_front": make_simple("tecla_preta_frente", srgb('#060607'),
                                   roughness=0.62, coat=0.0, specular=0.08),
        "plaque": make_plaque(),
        "metal": make_simple("metal_claro", srgb('#8B9094'),
                             roughness=0.32, metallic=1.0),
        "screw": make_simple("parafuso_escuro", srgb('#2E2C2A'),
                             roughness=0.45, metallic=0.8),
        "jack_metal": make_simple("jack_metal", srgb('#6A6E72'),
                                  roughness=0.38, metallic=1.0),
        # aro do jack ciclo 4: metal escovado claro e definido (Dora:
        # roughness 0,35-0,50, sem cromado); separado p/ nao clarear
        # os trilhos do painel que usam jack_metal (aprovados)
        "jack_rim": make_simple("jack_aro", srgb('#9BA1A6'),
                                roughness=0.32, metallic=1.0),
        # ciclo 4: labio um passo mais claro (Severa: #281305 faixa
        # quase preta; alvo Dora ~#421E0C) + veio calmo igual a faixa
        "wood_lip": make_wood("nogueira_labio", axis='x', offset=(0.53, 0.71, 0.19),
                              palette=('#2E1A0D', '#452812', '#65401F',
                                       '#724824', '#80522C'),
                              rough=(0.55, 0.68), coat=0.10, scratch=0.08,
                              warp_amp=0.035, distortion=0.08),
        "dark": make_simple("preto_fundo", srgb('#141210'), roughness=0.92),
        "slot": make_simple("fenda_interior", srgb('#050404'), roughness=1.0, specular=0.03),
        "slot_wall": make_simple("fenda_parede", srgb('#171310'),
                                 roughness=0.85, specular=0.10),
        "slot_frame": make_simple("fenda_fio", srgb('#3A352E'),
                                  roughness=0.45, metallic=0.40, coat=0.10, specular=0.35),
        "front_shadow": make_simple("sombra_frentes", srgb('#6E5F4E'),
                                    roughness=0.95, specular=0.05),
        "divider": make_simple("divisoria", srgb('#8A7F70'),
                               roughness=0.62, specular=0.25),
        # feltro discreto marrom-preto, SEM faixa vermelha (Dora §1.4/§6)
        "felt": make_simple("feltro", srgb('#1E140D'), roughness=1.0, specular=0.1),
        "bed": make_simple("leito", srgb('#17100B'), roughness=0.88),
        "carcaca": make_simple("carcaca_sombra", srgb('#2A180D'), roughness=0.85),
        "backdrop": make_backdrop(),
    }

    scene.render.resolution_x = args.width
    scene.render.resolution_y = round(args.width * 1648 / 2560)
    scene.render.resolution_percentage = 100
    build(mats)
    setup_lights()
    setup_camera(scene)
    setup_compositor(scene)

    scene.render.engine = 'CYCLES'
    cycles = scene.cycles
    cycles.device = 'CPU'
    cycles.samples = args.samples
    cycles.use_adaptive_sampling = True
    cycles.adaptive_threshold = args.threshold
    cycles.adaptive_min_samples = 16
    cycles.use_denoising = False          # build sem OpenImageDenoiser
    cycles.max_bounces = 4
    cycles.diffuse_bounces = 2
    cycles.glossy_bounces = 2
    cycles.transparent_max_bounces = 2
    cycles.caustics_reflective = False
    cycles.caustics_refractive = False
    scene.render.image_settings.file_format = 'PNG'
    scene.view_settings.view_transform = 'AgX'
    scene.view_settings.exposure = 0.0

    out = os.path.abspath(args.out)
    os.makedirs(os.path.dirname(out), exist_ok=True)
    scene.render.filepath = out
    print("RENDER %dx%d samples=%d threshold=%.3f -> %s"
          % (scene.render.resolution_x, scene.render.resolution_y,
             args.samples, args.threshold, out))
    t0 = time.time()
    bpy.ops.render.render(write_still=True)
    print("RENDER_OK tempo=%.1fs arquivo=%s" % (time.time() - t0, out))


if __name__ == "__main__":
    main()

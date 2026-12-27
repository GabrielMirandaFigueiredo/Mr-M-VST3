#!/usr/bin/env python3
"""Sprites/filmstrips 3D dos controles do Mr. M (Vera, agente 2).

Renderiza em Blender 4.0.2/Cycles CPU, fundo transparente, sombra projetada
incluida no sprite (shadow catcher), luz casada com a cena do Otto
(docs/3d-agente-1-otto.md): key quente acima-frente-esquerda, fill frio
suave a direita, AgX exposicao 0, use_denoising=False (build sem OIDN).

Convencoes (contrato com o codigo / Ciro):
  - Plano do painel = XY do Blender, +Z para fora do painel, +Y = cima
    na imagem. Camera ortografica inclinada TILT_DEG em relacao ao eixo
    do knob, vendo um pouco da lateral inferior (elipse sutil).
  - Knobs: grade 7x7 de quadros 192x192 (1344x1344), frame-major por
    linha (frame 0 = canto superior esquerdo). Frame i -> angulo
    a = -135 + i*270/48 graus (a=0 ponteiro para cima, positivo =
    horario visto de frente). Valor normalizado v em [0,1]:
    i = round(v*48). Knob ocupa ~62% da largura do quadro; o centro
    visual fica no centro do quadro (ver relatorio p/ bbox medido).
  - Rockers (CICLO 5, gangorra/lever; contrato de frames INALTERADO):
    peca colorida dobrada sobre pivo transversal, crista a ~65% do
    comprimento a partir da ponta PRESSIONADA, vao triangular escuro
    sob a ponta LEVANTADA; so a parte colorida aparece (sem metal,
    placa, pino ou parafuso -- Dora docs/3d-agente-5-dora.md secao 12).
    Horizontal: frame 180x84, frame0 = ponta ESQUERDA levantada,
    frame1 = DIREITA levantada. Vertical: frame 84x180, frame0 =
    SUPERIOR levantada, frame1 = INFERIOR levantada. Os dois estados
    sao a mesma malha espelhada no eixo do balanco, com luz/sombra
    recalculadas (nao espelhadas); vertical renderizado girado no
    plano do painel, luz fixa -- nao girar o sprite no codigo.
    ON = ponta levantada apontando p/ o rotulo (Dora 12.3): horizontais
    ON=frame1, WHITE=frame0/PINK=frame1; OSC.3 CONTROL e POWER (ON
    embaixo) precisam de invertRaised=true no editor (Ciro).
  - Knobs (CICLO 3): duas variantes por tipo, knob_<tipo>.png (A) e
    knob_<tipo>_b.png (B), mesma grade/mapeamento; alternar A/B por
    knob no layout p/ quebrar o clone (quadrante de luz +-13 graus,
    tom/aneis/desgaste diferentes).
  - Roda: 9 frames 64x320 lado a lado; frame k = fase de estria
    k/9 do passo (loop perfeito). Mapear valor -> fase continua e
    interpolar entre frames vizinhos (ou frame mais proximo).
  - LEDs: 2 frames 64x64: frame0 apagado, frame1 aceso.

Uso:
  blender -b --python tools/render_sprites.py -- [--only nome] \
      [--samples N] [--outdir assets] [--test]
  blender -b --python tools/render_sprites.py -- --preview
      (gera docs/3d-sprites-preview.png a partir dos PNGs em assets/)
"""
import argparse
import math
import os
import sys
import time

import bpy
from mathutils import Vector

# ---------------------------------------------------------------- constantes
TILT_DEG = 16.0            # camera vs eixo do knob (elipse sutil)
KNOB_CELL = 192            # px por quadro
KNOB_GRID = 7              # 7x7 = 49 frames
KNOB_FILL = 0.62           # diametro do knob / largura do quadro
PX_PER_UNIT_KNOB = KNOB_CELL * KNOB_FILL / 2.0   # knob tem raio 1

ROCKER_CELL_H = (180, 84)  # frame horizontal
ROCKER_CELL_V = (84, 180)  # frame vertical
ROCKER_PX_PER_UNIT = 46.0  # corpo 2.0 x 0.72 unid -> ~92x33 px no frame

WHEEL_CELL = (64, 320)
WHEEL_FRAMES = 9
LED_CELL = (64, 64)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def srgb(hexstr):
    """#RRGGBB -> linear RGB tuple (para Base Color)."""
    h = hexstr.lstrip('#')
    out = []
    for i in (0, 2, 4):
        c = int(h[i:i + 2], 16) / 255.0
        out.append(c / 12.92 if c <= 0.04045 else ((c + 0.055) / 1.055) ** 2.4)
    return tuple(out) + (1.0,)


# ---------------------------------------------------------------- cena base
def clear_scene():
    bpy.ops.object.select_all(action='SELECT')
    bpy.ops.object.delete()
    for coll in (bpy.data.meshes, bpy.data.materials, bpy.data.lights,
                 bpy.data.cameras, bpy.data.worlds):
        for item in list(coll):
            coll.remove(item)


def look_at(obj, target):
    direction = Vector(target) - obj.location
    obj.rotation_euler = direction.to_track_quat('-Z', 'Y').to_euler()


def setup_world(variant=0):
    """Estudio fake p/ reflexo no aluminio: softbox quente cima-esquerda
    (glossy) + base escura (difuso). Sem isso o metal vira plastico cinza."""
    world = bpy.data.worlds.new("estudio")
    world.use_nodes = True
    nt = world.node_tree
    nt.nodes.clear()
    out = nt.nodes.new('ShaderNodeOutputWorld')
    bg_gloss = nt.nodes.new('ShaderNodeBackground')
    bg_diff = nt.nodes.new('ShaderNodeBackground')
    bg_diff.inputs['Color'].default_value = (0.030, 0.027, 0.024, 1)
    bg_diff.inputs['Strength'].default_value = 0.55
    mix = nt.nodes.new('ShaderNodeMixShader')
    lp = nt.nodes.new('ShaderNodeLightPath')
    # direcao do raio
    tc = nt.nodes.new('ShaderNodeTexCoord')
    # no shader de mundo, Normal aponta CONTRA o raio: inverter p/ obter
    # a direcao de reflexao (verificado em render de teste)
    neg = nt.nodes.new('ShaderNodeVectorMath'); neg.operation = 'SCALE'
    neg.inputs['Scale'].default_value = -1.0
    nt.links.new(tc.outputs['Normal'], neg.inputs[0])
    # blob quente: dot(dir, key_dir) ^ p
    def blob(direction, power, color):
        dot = nt.nodes.new('ShaderNodeVectorMath'); dot.operation = 'DOT_PRODUCT'
        dot.inputs[1].default_value = direction
        clamp = nt.nodes.new('ShaderNodeMath'); clamp.operation = 'MAXIMUM'
        clamp.inputs[1].default_value = 0.0
        pw = nt.nodes.new('ShaderNodeMath'); pw.operation = 'POWER'
        pw.inputs[1].default_value = power
        scale = nt.nodes.new('ShaderNodeVectorMath'); scale.operation = 'SCALE'
        scale.inputs[0].default_value = color
        nt.links.new(neg.outputs['Vector'], dot.inputs[0])
        nt.links.new(dot.outputs['Value'], clamp.inputs[0])
        nt.links.new(clamp.outputs[0], pw.inputs[0])
        nt.links.new(pw.outputs[0], scale.inputs['Scale'])
        return scale.outputs['Vector']
    # Ciclo 2: blob LARGO e fraco. O blob estreito/intenso do ciclo 1
    # (potencia 30+48, intensidade ~5,6) fazia a tampa ler perola/domo
    # com ponto brilhante; cone de luz torneado pede quadrante largo.
    # Ciclo 3: blob mais estreito e deslocado p/ cima-esquerda; o cone
    # raso da tampa reflete o blob num QUADRANTE (sup-esq claro, inf-dir
    # cinza escuro), nao num ponto central perolado. Variante B gira o
    # azimute ~13 graus e baixa a intensidade ~10% (anti-clone, Dora 4).
    # Ciclo 4: com o cone raso (inclinacao ~3 graus), o raio refletido
    # do setor superior-esquerdo da tampa sai a ~(-0,08/0,36/0,93);
    # o blob antigo a 40 graus da normal era perdido e a tampa lia
    # disco escuro (cunha L102 contra alvo Dora 11.4 de ~215). Blob
    # centrado nesse eixo; variante B gira o azimute ~30 graus p/ a
    # cunha girar ~15 graus (A/B anti-clone).
    if variant == 0:
        kdir, kint = (-0.22, 0.30, 0.925), 1.0
    else:
        kdir, kint = (-0.40, 0.22, 0.89), 0.92
    # Ciclo 4: blob mais estreito + fills fracos -> reflexo da tampa
    # conica vira QUADRANTE em cunha (sup-esq claro, inf-dir cinza
    # medio pelo fill/base), nao gradiente radial perolado.
    key = blob(kdir, 28.0, (1.20*kint, 0.96*kint, 0.66*kint))
    key_core = blob(kdir, 120.0, (4.50*kint, 3.60*kint, 2.41*kint))
    fill = blob((0.78, -0.10, 0.62), 3.0, (0.20, 0.24, 0.34))  # fill frio dir
    top = blob((0.05, 0.80, 0.55), 5.0, (0.08, 0.068, 0.052))   # faixa de topo
    # variante 2 (rocker preto, ciclo 5b): bounce frontal fraco -- em
    # angulo rasante a parede preta refletia o blob e lia fio de metal
    front_i = (0.04, 0.038, 0.036) if variant == 2 else (0.11, 0.105, 0.10)
    front = blob((0.0, -0.55, 0.84), 2.5, front_i)  # bounce frontal
    add1 = nt.nodes.new('ShaderNodeVectorMath'); add1.operation = 'ADD'
    add2 = nt.nodes.new('ShaderNodeVectorMath'); add2.operation = 'ADD'
    add3 = nt.nodes.new('ShaderNodeVectorMath'); add3.operation = 'ADD'
    add4 = nt.nodes.new('ShaderNodeVectorMath'); add4.operation = 'ADD'
    base = nt.nodes.new('ShaderNodeVectorMath'); base.operation = 'ADD'
    base.inputs[0].default_value = (0.090, 0.086, 0.082)
    nt.links.new(key, add1.inputs[0]); nt.links.new(key_core, add1.inputs[1])
    nt.links.new(add1.outputs['Vector'], add2.inputs[0])
    nt.links.new(fill, add2.inputs[1])
    nt.links.new(add2.outputs['Vector'], add3.inputs[0])
    nt.links.new(top, add3.inputs[1])
    nt.links.new(add3.outputs['Vector'], add4.inputs[0])
    nt.links.new(front, add4.inputs[1])
    nt.links.new(add4.outputs['Vector'], base.inputs[1])
    nt.links.new(base.outputs['Vector'], bg_gloss.inputs['Color'])
    bg_gloss.inputs['Strength'].default_value = 1.0
    nt.links.new(lp.outputs['Is Glossy Ray'], mix.inputs['Fac'])
    nt.links.new(bg_diff.outputs[0], mix.inputs[1])
    nt.links.new(bg_gloss.outputs[0], mix.inputs[2])
    nt.links.new(mix.outputs[0], out.inputs['Surface'])
    bpy.context.scene.world = world


def add_area(name, location, energy, color, size, size_y):
    data = bpy.data.lights.new(name, 'AREA')
    data.energy = energy
    data.color = color
    data.shape = 'RECTANGLE'
    data.size, data.size_y = size, size_y
    obj = bpy.data.objects.new(name, data)
    bpy.context.collection.objects.link(obj)
    obj.location = location
    look_at(obj, (0, 0, 0))
    # metal reflete o estudio do mundo (controlado), nao a area light:
    # sem isso a tampa vira disco branco (radiancia da area >> mundo)
    obj.visible_glossy = False
    obj.visible_transmission = False
    return obj


def setup_lights(scale=1.0, key_energy=3.7, key_color=(1.0, 0.80, 0.58),
                 key_angle=7.0, fill_energy=0.22):
    """Key/fill DIRECIONAIS (sun): mesma direcao de luz e de sombra em
    todos os quadros da grade. Ciclos 1-3 usavam area lights perto da
    cena e a sombra girava conforme a posicao do knob na grade 7x7
    (centroide da sombra variava de (48,69) a (153,97) no quadro) --
    sombra incoerente ao girar o knob. Sun com angulo = penumbra."""
    def sun(name, location, energy, color, angle_deg, shadow=True):
        data = bpy.data.lights.new(name, 'SUN')
        data.energy = energy
        data.color = color
        data.angle = math.radians(angle_deg)
        obj = bpy.data.objects.new(name, data)
        bpy.context.collection.objects.link(obj)
        obj.location = location
        look_at(obj, (0, 0, 0))
        obj.visible_glossy = False
        obj.visible_transmission = False
        if hasattr(data, 'cycles'):
            data.cycles.cast_shadow = shadow
        return obj
    # direcao casada com a key do Otto: cima-esquerda-frente,
    # sombra curta p/ baixo-direita, uma so p/ todos os sprites
    sun("luz_chave", (-3.4, 4.6, 12.0), key_energy, key_color, key_angle)
    sun("luz_preenchimento", (9.0, -1.0, 8.0), fill_energy, (0.72, 0.80, 1.0),
        28.0, shadow=False)

def setup_camera(width_px, px_per_unit, tilt_deg=TILT_DEG):
    tilt = math.radians(tilt_deg)
    data = bpy.data.cameras.new("camera")
    data.type = 'ORTHO'
    # sensor_fit HORIZONTAL: com AUTO, cena em retrato (rocker vertical
    # 168x180) usa ortho_scale como ALTURA e zooma 180/168=1,071x --
    # era o salto/comprimento do vertical ciclo 5 (centro 6 px, 105x100).
    # Cenas paisagem/quadradas (knobs/roda/MODE/LED) nao mudam.
    data.sensor_fit = 'HORIZONTAL'
    data.ortho_scale = width_px / px_per_unit
    data.clip_start = 0.1
    data.clip_end = 200.0
    cam = bpy.data.objects.new("camera", data)
    bpy.context.collection.objects.link(cam)
    cam.location = (0, -math.sin(tilt) * 40.0, math.cos(tilt) * 40.0)
    look_at(cam, (0, 0, 0))
    bpy.context.scene.camera = cam
    return cam


def setup_render(width, height, samples, threshold=0.02):
    scene = bpy.context.scene
    scene.render.engine = 'CYCLES'
    cycles = scene.cycles
    cycles.device = 'CPU'
    cycles.samples = samples
    cycles.use_adaptive_sampling = True
    cycles.adaptive_threshold = threshold
    cycles.adaptive_min_samples = 12
    cycles.use_denoising = False  # build sem OIDN (verificado ciclo 3)
    cycles.max_bounces = 3
    cycles.use_light_tree = False
    cycles.diffuse_bounces = 1
    cycles.glossy_bounces = 2
    cycles.transparent_max_bounces = 2
    cycles.caustics_reflective = False
    cycles.caustics_refractive = False
    scene.render.resolution_x = width
    scene.render.resolution_y = height
    scene.render.resolution_percentage = 100
    scene.render.film_transparent = True
    scene.render.image_settings.file_format = 'PNG'
    scene.render.image_settings.color_mode = 'RGBA'
    scene.render.image_settings.compression = 15
    scene.view_settings.view_transform = 'AgX'
    scene.view_settings.look = 'None'
    scene.view_settings.exposure = 0.0
    scene.view_settings.gamma = 1.0


def add_shadow_catcher(width_units, height_units):
    bpy.ops.mesh.primitive_plane_add(size=1.0, location=(0, 0, 0))
    plane = bpy.context.active_object
    plane.name = "shadow_catcher"
    plane.scale = (width_units, height_units, 1.0)
    plane.is_shadow_catcher = True
    return plane


def grid_pos(col, row, cols, rows, cell_w_px, cell_h_px, px_per_unit,
             tilt_deg=TILT_DEG):
    """Posicao no plano do painel p/ o centro projetado cair no centro
    da celula (compensa o encurtamento cos(tilt) em Y)."""
    tilt = math.radians(tilt_deg)
    x = (col - (cols - 1) / 2.0) * cell_w_px / px_per_unit
    y = ((rows - 1) / 2.0 - row) * cell_h_px / px_per_unit / math.cos(tilt)
    return x, y


# ---------------------------------------------------------------- materiais
def principled(mat):
    return mat.node_tree.nodes['Principled BSDF']


def make_baquelite(cap_r=0.62):
    mat = bpy.data.materials.new("baquelite")
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = principled(mat)
    bsdf.inputs['Roughness'].default_value = 0.32
    bsdf.inputs['Specular IOR Level'].default_value = 0.40
    bsdf.inputs['Coat Weight'].default_value = 0.25
    bsdf.inputs['Coat Roughness'].default_value = 0.18
    # anel superior ao redor da tampa em recesso: escurece entre a
    # tampa e o ombro (r cap_r..0,92) p/ a saia nao ler donut largo;
    # a parede lateral flautada (r>0,92) mantem o acetinado.
    tc = nt.nodes.new('ShaderNodeTexCoord')
    sep = nt.nodes.new('ShaderNodeSeparateXYZ')
    nt.links.new(tc.outputs['Object'], sep.inputs['Vector'])
    comb = nt.nodes.new('ShaderNodeCombineXYZ')
    nt.links.new(sep.outputs['X'], comb.inputs['X'])
    nt.links.new(sep.outputs['Y'], comb.inputs['Y'])
    length = nt.nodes.new('ShaderNodeVectorMath')
    length.operation = 'LENGTH'
    nt.links.new(comb.outputs['Vector'], length.inputs[0])
    mr = nt.nodes.new('ShaderNodeMapRange')
    mr.inputs['From Min'].default_value = 0.90
    mr.inputs['From Max'].default_value = 0.99
    mr.inputs['To Min'].default_value = 0.0
    mr.inputs['To Max'].default_value = 1.0
    if hasattr(mr, 'clamp'):
        mr.clamp = True
    nt.links.new(length.outputs['Value'], mr.inputs['Value'])
    mix = nt.nodes.new('ShaderNodeMixRGB')
    base = srgb('#2A2622')
    mix.inputs[1].default_value = tuple(c * 0.50 for c in base[:3]) + (1.0,)
    mix.inputs[2].default_value = base
    nt.links.new(mr.outputs['Result'], mix.inputs['Fac'])
    nt.links.new(mix.outputs['Color'], bsdf.inputs['Base Color'])
    return mat


def make_aluminum(ring_freq=90.0, rough_lo=0.36, rough_hi=0.46,
                  base=(0.46, 0.44, 0.415), cap_r=0.58, wear_radii=(),
                  variant=0):
    """Aluminio torneado (ciclo 3): aneis concentricos + estrias radiais
    finas (escovado) modulando roughness/bump, borda escurecendo e
    1-2 arcos de desgaste polidos. A tampa e um cone raso com plato
    central (cap_profile): o reflexo do softbox vira quadrante
    deslocado, sem apice perolado."""
    mat = bpy.data.materials.new("aluminio_torneado")
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = principled(mat)
    bsdf.inputs['Metallic'].default_value = 1.0
    bsdf.inputs['Anisotropic'].default_value = 0.8
    tangent = nt.nodes.new('ShaderNodeTangent')
    tangent.direction_type = 'UV_MAP'
    nt.links.new(tangent.outputs['Tangent'], bsdf.inputs['Tangent'])
    tc = nt.nodes.new('ShaderNodeTexCoord')
    sep = nt.nodes.new('ShaderNodeSeparateXYZ')
    nt.links.new(tc.outputs['Object'], sep.inputs['Vector'])
    comb = nt.nodes.new('ShaderNodeCombineXYZ')
    nt.links.new(sep.outputs['X'], comb.inputs['X'])
    nt.links.new(sep.outputs['Y'], comb.inputs['Y'])
    comb.inputs['Z'].default_value = 0.0
    length = nt.nodes.new('ShaderNodeVectorMath')
    length.operation = 'LENGTH'
    nt.links.new(comb.outputs['Vector'], length.inputs[0])
    r_out = length.outputs['Value']

    def math1(op, a, b=None):
        n = nt.nodes.new('ShaderNodeMath'); n.operation = op
        nt.links.new(a, n.inputs[0])
        if b is not None:
            if hasattr(b, 'name') or str(type(b)).endswith("NodeSocket'>"):
                nt.links.new(b, n.inputs[1])
            else:
                n.inputs[1].default_value = b
        return n.outputs[0]

    def map_range(src, fmin, fmax, tmin, tmax):
        mr = nt.nodes.new('ShaderNodeMapRange')
        mr.inputs['From Min'].default_value = fmin
        mr.inputs['From Max'].default_value = fmax
        mr.inputs['To Min'].default_value = tmin
        mr.inputs['To Max'].default_value = tmax
        if hasattr(mr, 'clamp'):
            mr.clamp = True
        nt.links.new(src, mr.inputs['Value'])
        return mr.outputs['Result']

    # aneis torneados
    ring = math1('SINE', math1('MULTIPLY', r_out, ring_freq))
    # estrias radiais do escovado: sin(72*theta + 14*r) (leve espiral)
    ang = nt.nodes.new('ShaderNodeMath'); ang.operation = 'ARCTAN2'
    nt.links.new(sep.outputs['Y'], ang.inputs[0])
    nt.links.new(sep.outputs['X'], ang.inputs[1])
    streak = math1('SINE', math1('ADD', math1('MULTIPLY', ang.outputs[0], 72.0),
                                 math1('MULTIPLY', r_out, 14.0)))
    tex = math1('ADD', math1('MULTIPLY', ring, 0.85),
                math1('MULTIPLY', streak, 0.30))
    # some a textura perto do centro (sem estrela/mamilo no plato)
    tex = math1('MULTIPLY', tex,
                map_range(r_out, 0.015, cap_r * 0.42, 0.02, 1.0))
    rough = map_range(tex, -1.12, 1.12, rough_lo, rough_hi)
    # arcos de desgaste: aneis polidos (roughness menor) em raios dados
    for r0 in wear_radii:
        d = math1('DIVIDE', math1('SUBTRACT', r_out, r0), 0.010)
        arc = math1('POWER', math1('ADD', math1('MULTIPLY', d, d), 1.0), -1.0)
        rough = math1('SUBTRACT', rough, math1('MULTIPLY', arc, 0.08))
    nt.links.new(rough, bsdf.inputs['Roughness'])
    bump = nt.nodes.new('ShaderNodeBump')
    bump.inputs['Strength'].default_value = 0.020
    bump.inputs['Distance'].default_value = 0.0016
    nt.links.new(tex, bump.inputs['Height'])
    nt.links.new(bump.outputs['Normal'], bsdf.inputs['Normal'])
    # cor base: escurece p/ a borda (vignette do torneado) e leve
    # variacao quente pelos aneis
    rim = map_range(r_out, cap_r * 0.88, cap_r * 1.0, 0.0, 1.0)
    mix = nt.nodes.new('ShaderNodeMixRGB')
    mix.inputs[1].default_value = base + (1.0,)
    mix.inputs[2].default_value = tuple(c * 0.85 for c in base) + (1.0,)
    nt.links.new(rim, mix.inputs['Fac'])
    # Cunha angular do cone de luz (Dora 11.4): fator pela direcao da
    # NORMAL em espaco do painel -- o cone e simetrico, entao a cunha
    # fica fixa na luz enquanto o knob gira (coordenada de objeto
    # giraria junto e denunciaria sprite). Centro da cunha sup-esq
    # (variante B +15 graus), oposto cinza medio, sem gradiente radial.
    geo = nt.nodes.new('ShaderNodeNewGeometry')
    nsep = nt.nodes.new('ShaderNodeSeparateXYZ')
    nt.links.new(geo.outputs['Normal'], nsep.inputs['Vector'])
    cx, cy = (-0.707, 0.707) if variant == 0 else (-0.866, 0.500)
    dot = math1('ADD', math1('MULTIPLY', nsep.outputs['X'], cx),
                math1('MULTIPLY', nsep.outputs['Y'], cy))
    mag = math1('SQRT', math1('ADD',
                math1('MULTIPLY', nsep.outputs['X'], nsep.outputs['X']),
                math1('MULTIPLY', nsep.outputs['Y'], nsep.outputs['Y'])))
    d = math1('DIVIDE', dot, math1('MAXIMUM', mag, 0.012))
    t = map_range(d, -1.0, 1.0, 0.0, 1.0)
    t = math1('POWER', t, 1.6)
    gate = map_range(mag, 0.008, 0.035, 0.0, 1.0)
    wedge = math1('ADD', math1('MULTIPLY', gate,
                  math1('SUBTRACT', map_range(t, 0.0, 1.0, 0.78, 1.68), 1.0)), 1.0)
    scale = nt.nodes.new('ShaderNodeVectorMath')
    scale.operation = 'SCALE'
    nt.links.new(mix.outputs['Color'], scale.inputs[0])
    nt.links.new(wedge, scale.inputs['Scale'])
    nt.links.new(scale.outputs['Vector'], bsdf.inputs['Base Color'])
    return mat

def make_simple(name, hexcolor, roughness=0.5, metallic=0.0, coat=0.0,
                emission=None, emission_strength=0.0):
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    bsdf = principled(mat)
    bsdf.inputs['Base Color'].default_value = srgb(hexcolor)
    bsdf.inputs['Roughness'].default_value = roughness
    bsdf.inputs['Metallic'].default_value = metallic
    bsdf.inputs['Coat Weight'].default_value = coat
    bsdf.inputs['Coat Roughness'].default_value = 0.3
    if emission:
        bsdf.inputs['Emission Color'].default_value = srgb(emission)
        bsdf.inputs['Emission Strength'].default_value = emission_strength
    return mat


# ---------------------------------------------------------------- geometria
def lathe_mesh(name, profile, segments=192, flute_n=0, point_amp=0.0, smooth=True):
    """Superficie de revolucao em torno de Z.
    profile: lista de (r, z, flute_amp) da base ao topo.
    flute_amp: amplitude relativa da estria nesse anel.
    point_amp: ponta de gota em +Y (seletor), relativa.
    UV: u = angulo, v = indice do anel."""
    verts = []
    uvs = []
    for j, (r, z, amp) in enumerate(profile):
        for i in range(segments + 1):
            theta = 2.0 * math.pi * i / segments
            rr = r
            if amp and flute_n:
                # relevos das fotos: cristas largas, sulcos estreitos
                # e fundos (nao ondulacao senoidal fina)
                f = ((math.cos(flute_n * theta) + 1.0) / 2.0) ** 0.55 * 2.0 - 1.0
                rr *= 1.0 + amp * f
            if point_amp:
                # theta=pi/2 e +Y
                d = math.atan2(math.sin(theta - math.pi / 2),
                               math.cos(theta - math.pi / 2))
                rr *= 1.0 + point_amp * math.exp(-(d / 0.30) ** 2)
            verts.append((rr * math.cos(theta), rr * math.sin(theta), z))
            uvs.append((i / segments, j / max(1, len(profile) - 1)))
    faces = []
    ring = segments + 1
    for j in range(len(profile) - 1):
        for i in range(segments):
            a = j * ring + i
            faces.append((a, a + 1, a + 1 + ring, a + ring))
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    uv_layer = mesh.uv_layers.new(name="UVMap")
    for loop in mesh.loops:
        uv_layer.data[loop.index].uv = uvs[loop.vertex_index]
    for poly in mesh.polygons:
        poly.use_smooth = smooth
    return mesh


def add_object(name, mesh, material, parent=None, location=(0, 0, 0)):
    obj = bpy.data.objects.new(name, mesh)
    bpy.context.collection.objects.link(obj)
    if material:
        if not mesh.materials:
            mesh.materials.append(material)
        slot = obj.material_slots[0]
        slot.link = 'OBJECT'
        slot.material = material
    obj.location = location
    if parent:
        obj.parent = parent
    return obj


def empty_at(name, location, rot_z=0.0):
    obj = bpy.data.objects.new(name, None)
    bpy.context.collection.objects.link(obj)
    obj.location = location
    obj.rotation_euler = (0, 0, rot_z)
    return obj


# ---------------------------------------------------------------- knobs
# tipo -> (altura/diametro, tampa/diametro, perfil da saia, estrias)
KNOB_SPECS = {
    # ciclo 4: tampa no teto da Dora (saia preta estreita, sem donut);
    # seletor 0,40 = 40% do diametro (faixa 38-42% pedida), disco.
    'continuo': dict(h=1.00, cap_r=0.60, flute_n=10),
    'seletor': dict(h=1.02, cap_r=0.40, flute_n=0),
    'frequency': dict(h=0.92, cap_r=0.68, flute_n=12),
}
# Ciclo 2: variacao sutil do aluminio entre tipos (tom/roughness/aneis)
# Ciclo 3: aluminio mais escuro/aspero (mediana abaixo da tecla branca,
# quadrante claro sem estourar) e DUAS variantes por tipo (A/B).
ALUMINUM_SPECS = {
    # ciclo 4: roughness menor (reflexo direcional de quadrante) e
    # aneis mais finos; A/B mantidos (azimute/intensidade/tom).
    ('continuo', 0): dict(ring_freq=150.0, rough_lo=0.28, rough_hi=0.39,
                          base=(0.54, 0.525, 0.50), wear_radii=(0.43,)),
    ('continuo', 1): dict(ring_freq=128.0, rough_lo=0.32, rough_hi=0.43,
                          base=(0.50, 0.49, 0.47), wear_radii=(0.33, 0.50)),
    ('seletor', 0): dict(ring_freq=210.0, rough_lo=0.30, rough_hi=0.41,
                         base=(0.52, 0.51, 0.49), wear_radii=(0.27,)),
    ('seletor', 1): dict(ring_freq=176.0, rough_lo=0.34, rough_hi=0.45,
                         base=(0.49, 0.48, 0.46), wear_radii=(0.21, 0.33)),
    ('frequency', 0): dict(ring_freq=118.0, rough_lo=0.26, rough_hi=0.37,
                           base=(0.57, 0.555, 0.53), wear_radii=(0.50,)),
    ('frequency', 1): dict(ring_freq=140.0, rough_lo=0.30, rough_hi=0.41,
                           base=(0.53, 0.52, 0.50), wear_radii=(0.38, 0.57)),
}
# h em unidades de raio (diametro=2): continuo 0.62*D, seletor 0.60*D,
# frequency 0.52*D. cap_r = raio da tampa (tampa/D = cap_r, pois D=2).


def skirt_profile(kind, h, cap_r):
    # Fotos do Gabriel (14h50): continuo/frequency = flange basal
    # larga + corpo com ~10-12 relevos verticais fundos e glossy;
    # seletor = saia conica larga do chicken-head (corpo assimetrico
    # separado, ver chicken_head_mesh).
    if kind == 'continuo':
        return [
            (0.90, 0.0, 0.0), (1.0, 0.015, 0.0), (1.0, 0.075, 0.0),
            (0.93, 0.11, 0.010), (0.905, 0.17, 0.045),
            (0.92, 0.45, 0.055), (0.915, h - 0.22, 0.055),
            (0.90, h - 0.13, 0.045), (0.84, h - 0.07, 0.025),
            (0.72, h - 0.035, 0.010), (cap_r + 0.04, h - 0.02, 0.0),
            (cap_r + 0.01, h - 0.05, 0.0),
        ]
    if kind == 'frequency':
        return [
            (0.90, 0.0, 0.0), (1.0, 0.015, 0.0), (1.0, 0.07, 0.0),
            (0.94, 0.105, 0.008), (0.92, 0.16, 0.038),
            (0.93, h - 0.20, 0.046), (0.915, h - 0.12, 0.038),
            (0.88, h - 0.065, 0.020), (0.80, h - 0.035, 0.008),
            (cap_r + 0.04, h - 0.018, 0.0), (cap_r + 0.01, h - 0.045, 0.0),
        ]
    # seletor: saia conica larga (base do chicken-head)
    return [
        (0.92, 0.0, 0.0), (1.0, 0.02, 0.0), (0.99, 0.06, 0.0),
        (0.88, 0.16, 0.0), (0.74, 0.27, 0.0), (0.64, 0.36, 0.0),
        (0.60, 0.42, 0.0),
    ]


def chicken_head_mesh():
    """Corpo assimetrico do seletor (foto image-ae07bcca): dorso alto
    e plano atras, bico em cunha descendo p/ frente sobre a saia
    conica. Eixo do ponteiro = +Y. Loft de secoes ao longo de Y."""
    # (y, meia-largura, z_topo)
    stations = [(-0.64, 0.32, 0.88), (-0.52, 0.48, 0.99),
                (-0.30, 0.54, 1.02), (-0.05, 0.54, 1.02),
                (0.18, 0.48, 0.98), (0.42, 0.36, 0.90),
                (0.64, 0.23, 0.76), (0.84, 0.11, 0.58),
                (0.97, 0.015, 0.44)]
    zbase = 0.30
    verts = []
    for y, w, zt in stations:
        section = [(-w, zbase), (-w, zt - 0.14), (-w * 0.72, zt - 0.015),
                   (0.0, zt + 0.012), (w * 0.72, zt - 0.015),
                   (w, zt - 0.14), (w, zbase)]
        for x, z in section:
            verts.append((x, y, z))
    n = 7
    faces = []
    for j in range(len(stations) - 1):
        for i in range(n - 1):
            a = j * n + i
            faces.append((a, a + 1, a + 1 + n, a + n))
        a = j * n
        faces.append((a + n - 1, a, a + n, a + 2 * n - 1))
    faces.append(tuple(range(n - 1, -1, -1)))
    base = (len(stations) - 1) * n
    faces.append(tuple(range(base, base + n)))
    mesh = bpy.data.meshes.new("chicken_head")
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    mesh.uv_layers.new(name="UVMap")
    for poly in mesh.polygons:
        poly.use_smooth = True
    return mesh


def white_line_mesh(points, half_w=0.026):
    """Linha branca das fotos: faixa fina sobre a superficie seguindo
    pontos (y, z) no plano central x=0, levemente acima da peca."""
    verts = []
    for y, z in points:
        verts += [(-half_w, y, z), (half_w, y, z)]
    faces = []
    for j in range(len(points) - 1):
        a = j * 2
        faces.append((a, a + 1, a + 3, a + 2))
    mesh = bpy.data.meshes.new("linha_branca")
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    mesh.uv_layers.new(name="UVMap")
    return mesh


def cap_profile(cap_r, h, dome=0.038):
    """Tampa ciclo 4: CONE RETO raso de aluminio torneado (perfil
    linear, plato central minusculo de 1,2% p/ nao virar ponta). A
    normal do cone tem inclinacao constante e azimute variando: o
    reflexo do softbox vira cunha/quadrante com apice no centro
    (sup-esq claro, inf-dir cinza medio), como o cone de luz da
    Dora SS4. O domo curvo do ciclo 3 (z ~ 1-t^1,6) variava a
    inclinacao com o raio e lia bola perolada com gradiente radial."""
    pts = [(cap_r * 0.030, h + dome, 0.0)]
    for t in (0.25, 0.50, 0.75, 0.92):
        pts.append((cap_r * t, h + dome * (1.0 - t), 0.0))
    pts.append((cap_r * 0.985, h - 0.004, 0.0))   # quebra da borda
    pts.append((cap_r, h - 0.020, 0.0))           # parede da borda
    pts.append((cap_r * 0.965, h - 0.045, 0.0))
    return pts

def dot_mesh():
    return lathe_mesh("ponto", [
        (0.001, 0.024, 0.0), (0.058, 0.022, 0.0), (0.088, 0.012, 0.0),
        (0.097, 0.0, 0.0), (0.094, -0.03, 0.0)], segments=48)


def pointer_arm_mesh(h):
    """Braco ponteiro ciclo 3: triangular fino de prata envelhecida,
    nasce na BORDA da tampa (sem haste sobre a tampa = sem pirulito),
    base larga junto a tampa afinando ate a ponta na borda da saia,
    embutido seguindo a superficie (secoes casadas com skirt_profile)."""
    # secoes (y, meia-largura, z_topo, z_base)
    secs = [
        (0.365, 0.052, h + 0.004, h - 0.08),
        (0.46, 0.046, h - 0.002, h - 0.10),
        (0.62, 0.038, h - 0.010, h - 0.13),
        (0.78, 0.029, h - 0.020, h - 0.18),
        (0.86, 0.024, h - 0.110, h - 0.26),
        (0.92, 0.018, h - 0.320, h - 0.46),
        (0.985, 0.010, h - 0.700, h - 0.84),
        (1.025, 0.0015, h - 0.810, h - 0.92),
    ]
    verts = []
    for y, w, zt, zb in secs:
        verts += [(-w, y, zb), (w, y, zb), (w, y, zt), (-w, y, zt)]
    faces = []
    for j in range(len(secs) - 1):
        a = j * 4
        for k in range(4):
            faces.append((a + k, a + (k + 1) % 4,
                          a + 4 + (k + 1) % 4, a + 4 + k))
    faces.append((3, 2, 1, 0))
    a = (len(secs) - 1) * 4
    faces.append((a, a + 1, a + 2, a + 3))
    mesh = bpy.data.meshes.new("braco_ponteiro")
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    mesh.uv_layers.new(name="UVMap")
    for poly in mesh.polygons:
        poly.use_smooth = False
    return mesh

def build_knob(kind, mats, variant=0):
    """Meshes compartilhadas do tipo/variante. Variante B: cone da
    tampa um pouco mais raso e fase dos relevos deslocada meio lobo."""
    spec = KNOB_SPECS[kind]
    h, cap_r = spec['h'], spec['cap_r']
    skirt = lathe_mesh(f"saia_{kind}", skirt_profile(kind, h, cap_r),
                       segments=220, flute_n=spec['flute_n'])
    dome = {'frequency': 0.038, 'continuo': 0.036, 'seletor': 0.024}[kind]
    if variant:
        dome *= 0.85
    cap = lathe_mesh(f"tampa_{kind}", cap_profile(cap_r, h, dome),
                     segments=224, smooth=True)
    flute_rot = (math.pi / spec['flute_n']
                 if variant and spec['flute_n'] else 0.0)
    cap_z = 0.015
    parts = [(skirt, mats['baquelite'], (0, 0, 0), flute_rot),
             (cap, mats['aluminio'], (0, 0, cap_z), 0.0)]
    if kind == 'seletor':
        # chicken-head + tampa pequena recuada + linha branca no bico
        parts[1] = (cap, mats['aluminio'], (0, -0.05, 0.0), 0.0)
        parts.append((chicken_head_mesh(), mats['baquelite'],
                      (0, 0, 0), 0.0))
        line = white_line_mesh([
            (0.30, 1.005), (0.45, 0.935), (0.64, 0.795),
            (0.84, 0.615), (0.94, 0.50)], half_w=0.024)
        parts.append((line, mats['linha'], (0, 0, 0), 0.0))
    else:
        # linha branca lateral descendo pela saia ate a flange (foto)
        if kind == 'continuo':
            pts = [(0.65, h + 0.006), (0.76, h - 0.02), (0.87, h - 0.055),
                   (0.95, h - 0.16), (0.97, 0.45), (0.965, 0.18),
                   (0.985, 0.10), (0.99, 0.055)]
        else:
            pts = [(0.73, h + 0.006), (0.84, h - 0.02), (0.915, h - 0.06),
                   (0.96, h - 0.16), (0.975, 0.40), (0.97, 0.17),
                   (0.985, 0.095), (0.99, 0.05)]
        parts.append((white_line_mesh(pts), mats['linha'], (0, 0, 0), 0.0))
    return parts


def render_knob(kind, out_path, samples, test=False, variant=0):
    clear_scene()
    setup_world(variant)
    setup_lights(1.0)
    spec = dict(ALUMINUM_SPECS[(kind, variant)])
    spec['cap_r'] = KNOB_SPECS[kind]['cap_r']
    spec['variant'] = variant
    mats = {
        'baquelite': make_baquelite(KNOB_SPECS[kind]['cap_r']),
        'aluminio': make_aluminum(**spec),
        'linha': make_simple("linha_branca", '#F2EDE2', roughness=0.42,
                             coat=0.15),
        # prata envelhecida escura: le contra a saia preta sem pirulito
        'ponteiro': make_simple("ponteiro", '#A79C8C', roughness=0.38,
                                metallic=0.70, coat=0.05),
    }
    parts = build_knob(kind, mats, variant)
    cols = rows = KNOB_GRID
    if test:
        cols, rows = 3, 1
    for idx in range(cols * rows):
        col, row = idx % cols, idx // cols
        if test:
            angle = (-120.0, 0.0, 70.0)[idx]
        else:
            angle = -135.0 + idx * 270.0 / 48.0
        x, y = grid_pos(col, row, cols, rows, KNOB_CELL, KNOB_CELL,
                        PX_PER_UNIT_KNOB)
        h = KNOB_SPECS[kind]['h']
        y -= (h / 2.0) * math.tan(math.radians(TILT_DEG))
        grp = empty_at(f"knob_{idx}", (x, y, 0.0),
                       rot_z=-math.radians(angle))
        for mesh, mat, loc, rot_z in parts:
            obj = add_object(f"{mesh.name}_{idx}", mesh, mat, parent=grp,
                             location=loc)
            obj.rotation_euler = (0, 0, rot_z)
    add_shadow_catcher(cols * KNOB_CELL / PX_PER_UNIT_KNOB * 1.3,
                       rows * KNOB_CELL / PX_PER_UNIT_KNOB * 1.5)
    setup_camera(cols * KNOB_CELL, PX_PER_UNIT_KNOB)
    setup_render(cols * KNOB_CELL, rows * KNOB_CELL, samples)
    bpy.context.scene.render.filepath = out_path
    finish_render(out_path, cell=(KNOB_CELL, KNOB_CELL))

# ---------------------------------------------------------------- pos-processo
def compress_shadow_alpha(path, cell=None, exponent=2.1, factor=0.68,
                          win=(0.98, 0.26), win_rect=None, dark_cap=None):
    """O shadow catcher puro e escuro demais p/ o painel quase preto do
    fundo (a key domina; no fundo ha bounce da madeira/teclas diluindo).
    Comprime o alpha da sombra (a<250) com curva de potencia, preservando
    o corpo opaco. Contato continua o ponto mais escuro."""
    import numpy as np
    from PIL import Image
    im = Image.open(path).convert('RGBA')
    arr = np.asarray(im).astype(np.float64)
    a = arr[:, :, 3]
    shadow = 255.0 * (a / 255.0) ** exponent * factor
    w = np.clip((a - 235.0) / 15.0, 0.0, 1.0)
    w = w * w * (3.0 - 2.0 * w)
    out_a = a * w + shadow * (1.0 - w)
    if cell:
        cw, ch = cell
        yy, xx = np.mgrid[0:arr.shape[0], 0:arr.shape[1]]
        if win_rect is not None:
            # janela RETANGULAR do envelope aprovado (rocker ciclo 5b):
            # a elipse antiga cortava a cunha do vao no canto da ponta
            # levantada (r>win) e deixava a cauda lateral estourar o
            # envelope. win_rect=(off_x, off_y, meia_larg, meia_alt,
            # suavidade) em px de sprite, centro = centro da celula+off.
            ox, oy, hw, hh, soft = win_rect
            ax = np.abs((xx % cw) - (cw / 2.0 + ox))
            ay = np.abs((yy % ch) - (ch / 2.0 + oy))
            wx = np.clip((hw - ax) / soft, 0.0, 1.0)
            wy = np.clip((hh - ay) / soft, 0.0, 1.0)
            wx = wx * wx * (3.0 - 2.0 * wx)
            wy = wy * wy * (3.0 - 2.0 * wy)
            wgt = np.minimum(wx, wy)
        else:
            # janela eliptica por celula: a sombra some antes da borda
            # do quadro (sem costura quadrada sobre o painel)
            dx = ((xx % cw) - cw / 2.0) / (cw / 2.0)
            dy = ((yy % ch) - ch / 2.0) / (ch / 2.0)
            r = np.sqrt(dx * dx + dy * dy)
            wgt = np.clip((win[0] - r) / win[1], 0.0, 1.0)
            wgt = wgt * wgt * (3.0 - 2.0 * wgt)
        # corpo opaco preservado; sombra/cunha (alfa<250 ou pixel
        # quase preto) passa pela janela do envelope
        if dark_cap is not None:
            dark = arr[:, :, :3].max(axis=2) < dark_cap[0]
            keep = (a > 250.0) & ~dark
        else:
            keep = a > 250.0
        out_a = np.where(keep, out_a, out_a * wgt)
    if dark_cap is not None:
        # cunha do vao + sombra: pixel quase preto e SOMBRA, nao corpo
        # opaco -- sem o teto, cunha (alfa 0,965) sobre o shadow catcher
        # somava alfa>250 e inflava o bbox opaco (46 de altura, salto
        # no vertical). Teto 240 mantem o escuro visual identico.
        thr, cap = dark_cap
        dark = arr[:, :, :3].max(axis=2) < thr
        out_a = np.where(dark, np.minimum(out_a, cap), out_a)
    arr[:, :, 3] = out_a
    Image.fromarray(arr.astype(np.uint8), 'RGBA').save(path, optimize=True)


def finish_render(out_path, compress=True, cell=None, shadow=(2.1, 0.68),
                  win=(0.98, 0.26), win_rect=None, dark_cap=None):
    t0 = time.time()
    bpy.ops.render.render(write_still=True)
    if compress:
        compress_shadow_alpha(out_path, cell=cell,
                              exponent=shadow[0], factor=shadow[1],
                              win=win, win_rect=win_rect,
                              dark_cap=dark_cap)
    print(f"RENDER_OK {out_path} {time.time() - t0:.1f}s "
          f"{os.path.getsize(out_path) / 1024:.0f} KiB")


# ---------------------------------------------------------------- rockers
# CICLO 5 (Vera): chave gangorra (lever/paddle) de verdade -- Dora secao
# 12 (perfil medido nas fotos do Gabriel) + Luzia ciclo 5 (luz dos
# sprites). A peca e uma alavanca colorida dobrada sobre pivo
# transversal; so ela aparece sobre o painel: SEM metal, placa de
# montagem, pino ou parafuso (o metal das fotos fica sob o painel).
# Envelope/cores/hit aprovados no ciclo 4 intactos: frame 180x84 /
# 84x180, destino 90x42 / 42x90, alfa ~98x49 e opaco ~96x42 no
# horizontal. Contrato de frames inalterado: frame0 = primeira ponta
# levantada (esquerda/superior), frame1 = segunda (direita/inferior).
ROCKER_COLORS = {
    # mesma tabela aprovada do ciclo 4 (uma cor de plastico por peca;
    # o estado vem da geometria + cor por FACE, Dora 11.2/12.4)
    'laranja': '#E85A18',
    'azul': '#5E96B8',     # correcao final ciclo 5 (Severa P1.2): montado
                           # 117/148/154 verde-azulado/saturado (G~=B)
                           # vs alvo #8FA9B1/foto/ciclo 4 #94A9A9 --
                           # albedo dessaturado (+R, -B) p/ a familia
                           # cinza-azulada palida, sem perder deltaL
    'branco': '#FFEFCE',   # GLIDE/DECAY creme de verdade, nao cinza
    'preto': '#25282B',    # POWER: albedo levemente frio compensa a key
                           # quente p/ o renderizado cair no saliente
                           # alvo #38322B (P1 Severa: face 55/38/24,
                           # R-B=31 chocolate vs 13 do alvo; final 5)
}
# roughness acetinada da referencia (0,38-0,55); 0,28-0,34 dava
# streak especular na parede do preto (fio de metal no vertical)
ROCKER_ROUGH = {'laranja': 0.38, 'azul': 0.38, 'branco': 0.42, 'preto': 0.50}
# fator (linear) da face de descida do braco levantado em relacao ao
# topo pressionado (cor por face, Dora 12.4: deltaL 25-35, mesma matiz;
# a luz sozinha inverteria o sinal no frame0, cuja descida encara a
# key a esquerda -- assistencia de material como nos ciclos 3-4)
ROCKER_DARK = {'laranja': 0.44, 'azul': 0.51, 'branco': 0.40, 'preto': 0.24}
# ganho linear do albedo p/ o renderizado cair nos hex da Dora 11.2
ROCKER_GAIN = {'laranja': 0.78, 'azul': 1.42, 'branco': 1.75, 'preto': 1.45}  # azul dessaturado (correcao final); preto um passo mais escuro (P1.3 Severa: bicolor cinza/preto montado)
# CICLO 5b (correcao do preview, juizes Tito/Heitor/Severa): fator da
# crista na rampa (preto le por crista/aresta/vão, NAO clareando a cor),
# parede da camera mantendo a matiz um passo abaixo do topo (antes
# 0,60 uniforme + contato 0,72 = sola cinza granulada), parede de tras
# (aresta esquerda do vertical, fio de metal L104) bem mais escura, e
# realce da aresta do ombro (normal inclinada) sobretudo no preto.
ROCKER_CREST = {'laranja': 1.32, 'azul': 1.34, 'branco': 1.34, 'preto': 1.75}
ROCKER_RISE = {'laranja': 1.12, 'azul': 1.42, 'branco': 1.12, 'preto': 1.28}
ROCKER_WALL_FRONT = {'laranja': 0.95, 'azul': 1.42, 'branco': 0.88,
                     'preto': 0.16}
ROCKER_WALL_BACK = {'laranja': 0.42, 'azul': 0.42, 'branco': 0.42,
                    'preto': 0.14}
ROCKER_EDGE = {'laranja': 0.15, 'azul': 0.15, 'branco': 0.15, 'preto': 0.22}
# especular por cor: no preto o reflexo rasante da parede lia fio de
# metal (L~90 no vertical x topo 37); plastico preto acetinado nao tem
ROCKER_SPEC = {'laranja': 0.35, 'azul': 0.35, 'branco': 0.35, 'preto': 0.12}
ROCKER_COAT = {'laranja': 0.10, 'azul': 0.10, 'branco': 0.10, 'preto': 0.03}

ROCKER_L = 2.08            # comprimento da peca (unid.; 46 px/unid.)
ROCKER_WB = 0.420          # meia-largura da base (largura 0,74)
# Perfil da gangorra (Dora 12.1), t = 0 ponta pressionada -> 1 ponta
# levantada; z em fracao de L (envelope comprimido aprovado, nao a
# altura da peca solta das fotos de perfil):
#   topo pressionado quase paralelo ao painel, subida p/ a crista
#   transversal a t=0,645 (62-68%), descida do braco levantado ate a
#   ponta a ~altura do topo pressionado, face inferior diagonal
#   abrindo o vao triangular (altura ~0,18 L junto a ponta -- um
#   passo acima dos 0,12-0,16 L da Dora 12.1 porque a camera de 16
#   graus comprime Z por sin16; sem isso o vao some na projecao,
#   zerando em t~0,45). wt = meia-largura do topo: cresce p/ a ponta
#   levantada p/ a parede da camera afinar em cunha na projecao de
#   16 graus (parede pressionada 25-32% de H, ponta <=40% disso).
ROCKER_PROFILE = [
    # t,     z_topo, z_fundo, wt
    # ciclo 5b: topo pressionado PLANO (z const 0,00-0,30, <=3 graus),
    # subida RETA (estacoes colineares, sem concavidade mole), crista
    # 0,645, descida reta; wt menor no pressionado p/ a parede da
    # camera projetar 25-32% de H e afinar em cunha ate <=40% na ponta
    # levantada. z_fundo: vao zerando em t~0,50-0,58, max na ponta.
    (0.000, 0.255, 0.008, 0.305),
    (0.160, 0.255, 0.008, 0.312),
    (0.300, 0.255, 0.010, 0.320),
    (0.420, 0.306, 0.020, 0.332),
    (0.540, 0.357, 0.045, 0.344),
    (0.620, 0.391, 0.075, 0.352),
    (0.645, 0.397, 0.095, 0.356),   # crista transversal
    (0.685, 0.390, 0.120, 0.362),
    (0.760, 0.360, 0.148, 0.370),
    (0.850, 0.322, 0.168, 0.378),
    (0.930, 0.292, 0.182, 0.386),
    (1.000, 0.285, 0.188, 0.390),
]


def make_rocker_material(color, raised_side):
    """Plastico acetinado, cor por face da gangorra (Dora 12.4):
    topo pressionado = cor cheia, subida p/ a crista e a faixa mais
    clara, descida do braco levantado escurece p/ o hex 'fundo' da
    Dora 11.2 (mesma matiz), face inferior do vao em sombra profunda.
    raised_side=+1: ponta levantada em +X local; -1: espelhada.
    A rampa segue t (pressionada->levantada), nao o lado da tela:
    a geometria espelha entre frames e a luz recalcula por cima."""
    mat = bpy.data.materials.new(f"rocker_{color}")
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = principled(mat)
    # coat baixo (ciclo 5b): coat 0,25 em angulo rasante fazia a parede
    # refletir o estudio em cinza quente (sola dessaturada; no preto a
    # parede lia MAIS clara que o topo, L~75 x 50, e matava o estado)
    bsdf.inputs['Coat Weight'].default_value = ROCKER_COAT[color]
    bsdf.inputs['Coat Roughness'].default_value = 0.42
    bsdf.inputs['Specular IOR Level'].default_value = ROCKER_SPEC[color]
    tc = nt.nodes.new('ShaderNodeTexCoord')
    sep = nt.nodes.new('ShaderNodeSeparateXYZ')
    nt.links.new(tc.outputs['Object'], sep.inputs['Vector'])

    def map_range(src, fmin, fmax, tmin, tmax):
        mr = nt.nodes.new('ShaderNodeMapRange')
        mr.inputs['From Min'].default_value = fmin
        mr.inputs['From Max'].default_value = fmax
        mr.inputs['To Min'].default_value = tmin
        mr.inputs['To Max'].default_value = tmax
        if hasattr(mr, 'clamp'):
            mr.clamp = True
        nt.links.new(src, mr.inputs['Value'])
        return mr.outputs['Result']

    # t: 0 = ponta pressionada, 1 = ponta levantada (coords do objeto)
    t = map_range(sep.outputs['X'], -0.5 * ROCKER_L * raised_side,
                  0.5 * ROCKER_L * raised_side, 0.0, 1.0)
    dark = ROCKER_DARK[color]
    ramp = nt.nodes.new('ShaderNodeValToRGB')
    crest = ROCKER_CREST[color]
    rise = ROCKER_RISE[color]
    stops = [(0.0, 1.0), (0.30, 1.0), (0.50, rise), (0.62, rise + 0.08),
             (0.66, crest), (0.705, dark + 0.18), (0.82, dark + 0.04),
             (1.0, dark)]
    ramp.color_ramp.elements[0].position = stops[0][0]
    ramp.color_ramp.elements[0].color = (stops[0][1],) * 3 + (1.0,)
    ramp.color_ramp.elements[1].position = stops[-1][0]
    ramp.color_ramp.elements[1].color = (stops[-1][1],) * 3 + (1.0,)
    for pos, val in stops[1:-1]:
        el = ramp.color_ramp.elements.new(pos)
        el.color = (val, val, val, 1.0)
    nt.links.new(t, ramp.inputs['Fac'])
    factor = ramp.outputs['Color']
    # face inferior do vao: normal p/ baixo = sombra profunda, nunca
    # cor saturada (Dora 12.1); idem contato junto ao painel
    geo = nt.nodes.new('ShaderNodeNewGeometry')
    nsep = nt.nodes.new('ShaderNodeSeparateXYZ')
    nt.links.new(geo.outputs['Normal'], nsep.inputs['Vector'])
    absy = nt.nodes.new('ShaderNodeMath'); absy.operation = 'ABSOLUTE'
    nt.links.new(sep.outputs['Y'], absy.inputs[0])
    negy = nt.nodes.new('ShaderNodeMath'); negy.operation = 'MULTIPLY'
    negy.inputs[1].default_value = -1.0
    nt.links.new(sep.outputs['Y'], negy.inputs[0])
    # parede da camera (-Y local): matiz mantida, um passo abaixo do
    # topo; parede de tras (+Y): escura (sem fio de metal no vertical)
    wall_front = map_range(negy.outputs[0], 0.30, ROCKER_WB, 1.0,
                           ROCKER_WALL_FRONT[color])
    wall_back = map_range(sep.outputs['Y'], 0.30, ROCKER_WB, 1.0,
                          ROCKER_WALL_BACK[color])
    # aresta do ombro: normal inclinada (|ny| e nz medios) realcada --
    # no preto e ela + crista + cunha que denunciam o estado
    absny = nt.nodes.new('ShaderNodeMath'); absny.operation = 'ABSOLUTE'
    nt.links.new(nsep.outputs['Y'], absny.inputs[0])
    edge_a = map_range(absny.outputs[0], 0.30, 0.70, 0.0, 1.0)
    edge_b = map_range(nsep.outputs['Z'], 0.25, 0.75, 0.0, 1.0)
    edge_mul = nt.nodes.new('ShaderNodeMath')
    edge_mul.operation = 'MULTIPLY'
    nt.links.new(edge_a, edge_mul.inputs[0])
    nt.links.new(edge_b, edge_mul.inputs[1])
    edge_gain = nt.nodes.new('ShaderNodeMath')
    edge_gain.operation = 'MULTIPLY_ADD'
    edge_gain.inputs[1].default_value = ROCKER_EDGE[color]
    edge_gain.inputs[2].default_value = 1.0
    nt.links.new(edge_mul.outputs[0], edge_gain.inputs[0])
    for src in (wall_front, wall_back, edge_gain.outputs[0]):
        mulw = nt.nodes.new('ShaderNodeVectorMath')
        mulw.operation = 'SCALE'
        nt.links.new(factor, mulw.inputs[0])
        nt.links.new(src, mulw.inputs['Scale'])
        factor = mulw.outputs['Vector']
    under = map_range(nsep.outputs['Z'], -0.15, -0.75, 1.0, 0.16)
    # contato confinado a um fio junto ao painel (antes 0,72 ate
    # z=0,16 escurecia a parede inteira = sola uniforme)
    contact = map_range(sep.outputs['Z'], 0.0, 0.07, 0.55, 1.0)
    for src in (under, contact):
        mul = nt.nodes.new('ShaderNodeVectorMath')
        mul.operation = 'SCALE'
        nt.links.new(factor, mul.inputs[0])
        nt.links.new(src, mul.inputs['Scale'])
        factor = mul.outputs['Vector']
    albedo = tuple(c * ROCKER_GAIN[color]
                   for c in srgb(ROCKER_COLORS[color])[:3]) + (1.0,)
    mul = nt.nodes.new('ShaderNodeMixRGB')
    mul.blend_type = 'MULTIPLY'
    mul.inputs['Fac'].default_value = 1.0
    mul.inputs[1].default_value = albedo
    nt.links.new(factor, mul.inputs[2])
    nt.links.new(mul.outputs['Color'], bsdf.inputs['Base Color'])
    rough = map_range(t, 0.645, 1.0, ROCKER_ROUGH[color] - 0.03,
                      ROCKER_ROUGH[color] + 0.05)
    nt.links.new(rough, bsdf.inputs['Roughness'])
    return mat


def rocker_body_mesh(raised_side):
    """Malha rigida da gangorra (loft de secoes ao longo do eixo do
    balanco). raised_side=+1: ponta levantada em +X; -1: a MESMA
    malha espelhada em X (crista 65% <-> 35%, vao troca de ponta) --
    os dois estados do switch. Secao: parede lateral, ombro
    chanfrado, topo quase plano com coroa minima; fundo plano na
    diagonal do vao. Sem sulco/emenda desenhada: a crista le-se pela
    mudanca de inclinacao + luz."""
    verts = []
    for t, ztop_l, zbot_l, wt in ROCKER_PROFILE:
        x = raised_side * (t - 0.5) * ROCKER_L
        ztop, zbot = ztop_l * ROCKER_L, zbot_l * ROCKER_L
        wb = ROCKER_WB * (0.965 if t in (0.0, 1.0) else 1.0)
        section = [(-wb, zbot), (-wb, zbot + 0.45 * (ztop - zbot)),
                   (-wt - 0.015, ztop - 0.055), (-wt, ztop - 0.018),
                   (-0.55 * wt, ztop + 0.004), (0.0, ztop + 0.010),
                   (0.55 * wt, ztop + 0.004), (wt, ztop - 0.018),
                   (wt + 0.015, ztop - 0.055),
                   (wb, zbot + 0.45 * (ztop - zbot)), (wb, zbot)]
        for y, z in section:
            verts.append((x, y, z))
    n = 11
    faces = []
    for j in range(len(ROCKER_PROFILE) - 1):
        for i in range(n - 1):
            a = j * n + i
            faces.append((a, a + 1, a + 1 + n, a + n))
        a = j * n  # fundo (face inferior do vao / base pressionada)
        faces.append((a + n - 1, a, a + n, a + 2 * n - 1))
    faces.append(tuple(range(n - 1, -1, -1)))                    # ponta pressionada
    base = (len(ROCKER_PROFILE) - 1) * n
    faces.append(tuple(range(base, base + n)))                   # ponta levantada
    if raised_side < 0:  # espelho: inverte a orientacao das faces
        faces = [tuple(reversed(f)) for f in faces]
    mesh = bpy.data.meshes.new("rocker_gangorra")
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    mesh.uv_layers.new(name="UVMap")
    for poly in mesh.polygons:
        poly.use_smooth = True
    if hasattr(mesh, 'use_auto_smooth'):
        mesh.use_auto_smooth = True
        # 18 graus (ciclo 5b): com 42 a juncao pressionado/subida e a
        # crista arredondavam em concavidade mole; arestas de face leem
        # por luz, chanfro do bevel da o raio da crista (0,04-0,06 L)
        mesh.auto_smooth_angle = math.radians(18.0)
    return mesh


def rocker_gap_shadow_mesh(raised_side, orient='h'):
    """Recorte triangular escuro sob o braco levantado (Dora 12.2.2):
    cunha de sombra/AO rente ao painel sob o vao, alfa suave nas
    bordas. Nao e placa nem metal -- e o interior em sombra do vao
    somado a sombra projetada do shadow catcher, presente nos dois
    estados (a sombra projetada sozinha desloca p/ baixo-direita e
    nao preenche sob a ponta levantada a esquerda)."""
    # ciclo 5b: cunha SO sob a ponta levantada (t>=0,50, zerando em
    # X~0,50-0,58), sem passar da ponta (t<=1,0: era t=1,05 que
    # estourava o alfa p/ 103-107). Extensao p/ o lado -Y local: no
    # horizontal e a faixa triangular sob a ponta (12-18% de H); no
    # vertical -Y local = direita da tela, e a cunha projetada ao lado
    # do braco levantado (sem ela o vertical nao tinha vao visivel).
    # CORRECAO FINAL ciclo 5 (Severa P0, rodada integrada): no painel
    # MONTADO a cunha sumia contra o painel escuro (ext 0,11 = ~2,5 px
    # de design abaixo do corpo, alfa mediano da sombra 58 contra 166
    # nos knobs; inverter todos os booleanos mudava 2,7% dos pixels).
    # Extensao maior p/ baixo-direita (como a sombra dos knobs) e
    # ponta projetada um passo alem da ponta levantada (t=1,04, com
    # fade) -- triangular, sem virar moldura/base: sob a pressionada
    # continua so o fio de contato (t<0,50 sem cunha).
    # PREVIEW4 (bloqueio Tito no preview3, so vertical): no POWER
    # montado a cunha vertical (ext 0,30, nucleo alfa 242 ate ~3,5 px
    # de design alem do corpo, borda em penhasco) lia placa preta
    # solida/duplicado sobre a cheek de madeira e encobria o "ON".
    # Vertical: ext 0,30->0,18, sem projecao alem da ponta (t<=1,0);
    # nucleo/feather no material. Horizontal aprovado intocado.
    ext = 0.26 if orient == 'h' else 0.18
    ts = [0.50, 0.62, 0.74, 0.86, 0.95, 1.0, 1.04] if orient == 'h' \
        else [0.50, 0.62, 0.74, 0.86, 0.95, 1.0]
    ys = [-(ROCKER_WB + ext), -(ROCKER_WB + 0.35 * ext),
          -0.55 * ROCKER_WB, 0.0, 0.55 * ROCKER_WB, ROCKER_WB]
    verts = [(raised_side * (t - 0.5) * ROCKER_L, y, 0.004)
             for t in ts for y in ys]
    n = len(ys)
    faces = []
    for j in range(len(ts) - 1):
        for i in range(n - 1):
            a = j * n + i
            faces.append((a, a + n, a + n + 1, a + 1))
    if raised_side < 0:
        faces = [tuple(reversed(f)) for f in faces]
    mesh = bpy.data.meshes.new("rocker_vao_sombra")
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    mesh.uv_layers.new(name="UVMap")
    return mesh


def make_gap_shadow_material(raised_side, orient='h'):
    mat = bpy.data.materials.new("rocker_vao_sombra")
    mat.use_nodes = True
    nt = mat.node_tree
    nt.nodes.clear()
    out = nt.nodes.new('ShaderNodeOutputMaterial')
    transp = nt.nodes.new('ShaderNodeBsdfTransparent')
    # emissao escura sem luz (ciclo 5b): interior do vao em sombra
    # profunda LISO -- o diffuse antigo lia cinza-marrom granulado
    # (grão de Cycles na area em sombra) e a compressao de alfa o
    # clareava p/ sola. Alfa de nucleo 0,965: escuro sobre o painel
    # sem virar pixel opaco no bbox dos juizes.
    diffuse = nt.nodes.new('ShaderNodeEmission')
    diffuse.inputs['Color'].default_value = (0.009, 0.0068, 0.0050, 1.0)
    diffuse.inputs['Strength'].default_value = 1.0
    mix = nt.nodes.new('ShaderNodeMixShader')
    tc = nt.nodes.new('ShaderNodeTexCoord')
    sep = nt.nodes.new('ShaderNodeSeparateXYZ')
    nt.links.new(tc.outputs['Object'], sep.inputs['Vector'])

    def map_range(src, fmin, fmax, tmin, tmax):
        mr = nt.nodes.new('ShaderNodeMapRange')
        mr.inputs['From Min'].default_value = fmin
        mr.inputs['From Max'].default_value = fmax
        mr.inputs['To Min'].default_value = tmin
        mr.inputs['To Max'].default_value = tmax
        if hasattr(mr, 'clamp'):
            mr.clamp = True
        nt.links.new(src, mr.inputs['Value'])
        return mr.outputs['Result']

    t = map_range(sep.outputs['X'], -0.5 * ROCKER_L * raised_side,
                  0.5 * ROCKER_L * raised_side, 0.0, 1.0)
    # correcao final: rampa mais rapida e nucleo quase opaco -- a
    # cunha tem de ler sobre o painel escuro em design e 0,65x
    negy = nt.nodes.new('ShaderNodeMath'); negy.operation = 'MULTIPLY'
    negy.inputs[1].default_value = -1.0
    nt.links.new(sep.outputs['Y'], negy.inputs[0])
    if orient == 'h':
        along = map_range(t, 0.50, 0.74, 0.0, 0.99)
        tip_fade = map_range(t, 1.0, 1.04, 1.0, 0.30)
        ext = 0.26
        edge_front = map_range(negy.outputs[0], ROCKER_WB + 0.55 * ext,
                               ROCKER_WB + ext, 1.0, 0.0)
        factors = (tip_fade, edge_front)
    else:
        # PREVIEW4 (Tito, so vertical): sombra projetada, nao placa.
        # Dentro da pegada do corpo o vao continua escuro (fator 1);
        # fora dela o nucleo cai p/ 0,68 logo apos a borda e o feather
        # ocupa quase toda a extensao (0,18) -- sem plato opaco sobre
        # a cheek, madeira/serigrafia transparecem. Rampa ao longo
        # mais lenta (sem plato ate a ponta) e fade na ponta p/ nao
        # encobrir o "ON" abaixo do POWER (f1). A sombra do shadow
        # catcher (alfa ~156->0 em ~4 px de sprite) ja era suave e
        # fica como esta: e ela + este vao translucido que dao o dL.
        along = map_range(t, 0.50, 0.88, 0.0, 0.99)
        tip_fade = map_range(t, 0.90, 1.0, 1.0, 0.25)
        ext = 0.18
        core_out = map_range(negy.outputs[0], ROCKER_WB,
                             ROCKER_WB + 0.05, 1.0, 0.68)
        feather = map_range(negy.outputs[0], ROCKER_WB + 0.04,
                            ROCKER_WB + ext, 1.0, 0.0)
        factors = (tip_fade, core_out, feather)
    edge_back = map_range(sep.outputs['Y'], 0.62 * ROCKER_WB,
                          ROCKER_WB, 1.0, 0.0)
    alpha = along
    for src in factors + (edge_back,):
        mul = nt.nodes.new('ShaderNodeMath'); mul.operation = 'MULTIPLY'
        nt.links.new(alpha, mul.inputs[0])
        nt.links.new(src, mul.inputs[1])
        alpha = mul.outputs[0]
    nt.links.new(alpha, mix.inputs['Fac'])
    nt.links.new(transp.outputs[0], mix.inputs[1])
    nt.links.new(diffuse.outputs[0], mix.inputs[2])
    nt.links.new(mix.outputs[0], out.inputs['Surface'])
    return mat


def rounded_plate_mesh(name, w, h, z0, z1, radius):
    """Placa retangular de cantos arredondados (moldura do rocker)."""
    pts = []
    for cx, cy, a0 in ((w/2-radius, h/2-radius, 0), (-w/2+radius, h/2-radius, 90),
                       (-w/2+radius, -h/2+radius, 180), (w/2-radius, -h/2+radius, 270)):
        for k in range(5):
            a = math.radians(a0 + k * 22.5)
            pts.append((cx + radius * math.cos(a), cy + radius * math.sin(a)))
    verts = [(x, y, z0) for x, y in pts] + [(x, y, z1) for x, y in pts]
    n = len(pts)
    faces = [tuple(range(n - 1, -1, -1)), tuple(range(n, 2 * n))]
    for i in range(n):
        j = (i + 1) % n
        faces.append((i, j, j + n, i + n))
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    mesh.uv_layers.new(name="UVMap")
    return mesh


def render_rocker(color, orient, out_path, samples):
    clear_scene()
    setup_world(2 if color == 'preto' else 0)
    # Luzia ciclo 5 (sprites): mesma direcao aprovada (key acima-
    # frente-esquerda, sombra curta p/ baixo-direita), cor da chave
    # (1,0/0,64/0,38) ~3300 K, contraste um passo acima (key mais
    # forte e fonte menor = penumbra ~1/4, nucleo de contato escuro,
    # fill mais fraco). Knobs/MODE/roda mantem a luz aprovada deles.
    setup_lights(1.0, key_energy=3.9, key_color=(1.0, 0.64, 0.38),
                 key_angle=5.5, fill_energy=0.16)
    # fill frontal-baixo fraco: a parede da camera (voltada p/ longe
    # da key) le a mesma cor um passo mais escura, nao buraco preto
    data = bpy.data.lights.new("fill_parede", 'SUN')
    data.energy = 0.75
    data.color = (1.0, 0.86, 0.70)  # menos quente: parede mantem matiz
    data.angle = math.radians(30.0)
    fill_obj = bpy.data.objects.new("fill_parede", data)
    bpy.context.collection.objects.link(fill_obj)
    fill_obj.location = (4.0, -7.0, 10.0)
    look_at(fill_obj, (0, 0, 0))
    fill_obj.visible_glossy = False
    if hasattr(data, 'cycles'):
        data.cycles.cast_shadow = False
    cell = ROCKER_CELL_H if orient == 'h' else ROCKER_CELL_V
    for frame in range(2):
        x, y = grid_pos(frame, 0, 2, 1, cell[0], cell[1],
                        ROCKER_PX_PER_UNIT)
        # Contrato (inalterado): h frame0=esquerda levantada,
        # frame1=direita; v frame0=superior, frame1=inferior.
        # Vertical = mesma peca girada +90 graus no plano do painel
        # e renderizada nessa orientacao (luz/sombra fixas da cena).
        if orient == 'h':
            rot_z = 0.0
            raised_side = -1 if frame == 0 else 1
            dx, dy, scale_y = 0.0, -0.150, 1.0
        else:
            rot_z = math.radians(90)
            raised_side = 1 if frame == 0 else -1
            # Compensacao da projecao (ciclo 5b): a camera inclinada
            # soma z*sin(16) ao eixo do comprimento -- levantada em
            # cima alonga (98,8 px), embaixo encurta (93,2) e o centro
            # anda ~2 px. Escala Y por frame + dy recentram: os dois
            # estados ~97 px, centro +-1 px, sem salto ao alternar.
            # (O salto de 6 px em X era o sensor_fit, ver setup_camera.)
            dx = 0.0
            dy, scale_y = (-0.089, 0.980) if frame == 0 else (-0.133, 1.041)
        grp = empty_at(f"rocker_{frame}", (x + dx, y + dy, 0.0),
                       rot_z=rot_z)
        # escala no X LOCAL da peca (eixo do comprimento; no vertical
        # o rot_z=90 o leva p/ o Y do mundo -- escalar o Y local
        # alargava a peca em vez de compensar o comprimento)
        grp.scale = (scale_y, 1.0, 1.0)
        gap = add_object(f"vao_sombra_{frame}",
                         rocker_gap_shadow_mesh(raised_side, orient),
                         make_gap_shadow_material(raised_side, orient),
                         parent=grp)
        gap.visible_shadow = False
        obj = add_object(f"corpo_{frame}",
                         rocker_body_mesh(raised_side),
                         make_rocker_material(color, raised_side),
                         parent=grp)
        bev = obj.modifiers.new("chanfro", 'BEVEL')
        bev.width = 0.026
        bev.segments = 4
        bev.limit_method = 'ANGLE'
    add_shadow_catcher(2 * cell[0] / ROCKER_PX_PER_UNIT * 1.3,
                       cell[1] / ROCKER_PX_PER_UNIT * 1.6)
    setup_camera(2 * cell[0], ROCKER_PX_PER_UNIT)
    # threshold baixo so no rocker: a parede em sombra parava cedo no
    # adaptativo e lia granulada (sola) mesmo a 192 samples
    setup_render(2 * cell[0], cell[1], samples, threshold=0.006)
    bpy.context.scene.render.filepath = out_path
    # sombra que denuncia o estado: nucleo de contato escuro sob a
    # ponta levantada, penumbra contida (Luzia ciclo 5)
    # CORRECAO FINAL ciclo 5 (Severa P0): a compressao (2.35, 0.45)
    # esmagava a sombra p/ alfa mediano 58 (knobs: 166) e a janela
    # cortava a cunha na borda inferior -- no montado ela sumia.
    # Sombra na forca dos knobs (expoente/fator um passo alem do
    # padrao 2.1/0.68 deles, penumbra contida pelo tamanho da peca)
    # + janela um passo maior p/ baixo-direita, dentro da celula
    # destino 90x42/42x90 (corpo e bounds inalterados).
    # preview4: janela vertical um passo mais apertada/suave a
    # direita (zero em x=70 do sprite, borda do corpo ~61 intacta)
    win_rect = (1.0, 6.0, 53.0, 29.0, 6.0) if orient == 'h' else \
        (2.0, 0.0, 26.0, 52.0, 8.0)
    finish_render(out_path, cell=cell, shadow=(1.45, 0.88),
                  win_rect=win_rect, dark_cap=(24.0, 242.0))


# ---------------------------------------------------------------- roda
# (secao isolada da roda -- Otto ciclo 5; switches/MODE sao da Vera)
WHEEL_PX_PER_UNIT = 44.0
WHEEL_R = 4.4
WHEEL_Y_OFF = -0.20
WHEEL_RIB_PITCH = 0.24           # passo da estria: ~4,1 px design, 22-26 sulcos visiveis (Dora 11.5)
WHEEL_RIB_N = round(2 * math.pi * WHEEL_R / WHEEL_RIB_PITCH)
# Perspectiva da cavidade (Otto, ciclo 5; feedback do Gabriel 17h21):
# a fenda no fundo (placa horizontal, camera 42 graus/220 mm, a esquerda
# do eixo optico) NAO e um retangulo reto: medido em assets/fundo.png
# (cena 1280x824), as duas bordas longas inclinam dx/dy ~ -0,072 (pitch)
# e ~ -0,064 (mod), i.e. ~4,0 graus da vertical, topo deslocado p/ a
# direita; largura constante ~18,7 px de cena e extremidades horizontais
# (y~537,5 e ~642,5). E um paralelogramo: a correcao e CISALHAMENTO
# (shear), nao rotacao -- as estrias (transversais ao eixo, direcao
# esquerda-direita da placa) continuam horizontais, como as
# extremidades da fenda. Slope no sprite: -0,068 de cena corrigido pela
# anisotropia do destino 26x124 logicos (x0,925) sobre a celula 64x320
# -> -0,065 px de sprite por px de sprite. Aplicado pos-render em
# apply_wheel_perspective(); o desenho aprovado da roda nao muda.
WHEEL_SHEAR = -0.065             # dx/dy no sprite (topo p/ a direita)


def wheel_mesh():
    """Arco de disco (eixo X) com estrias ao redor da circunferencia.
    Ciclo 3: coroa com curvatura (centro alto, bordas descendo p/ a
    fenda), estria irregular (amplitude varia por estria e ao longo
    da largura, sulco secundario assimetrico) sem quebrar o loop de
    fase de 9 frames de forma visivel na escala de uso."""
    # ciclo 4: face larga e coroa achatada (cilindro creme que
    # preenche a fenda: 0,92 unid. = 40 px do sprite = ~16,4 px de
    # design no quadro 26x124, ~74% do vazio de ~19,3 px da fenda
    # nova do Otto ciclo 4 (sem moldura-trilho);
    # ciclo 3: 0,84 com bordas caindo cedo = lagarta estreita)
    profile = [(-0.435, -0.55, 0.0), (-0.435, -0.16, 0.08),
               (-0.42, -0.055, 0.35), (-0.378, -0.012, 0.75),
               (-0.284, 0.014, 1.0), (-0.132, 0.028, 1.0),
               (0.0, 0.033, 1.0), (0.132, 0.028, 1.0),
               (0.284, 0.014, 1.0), (0.378, -0.012, 0.75),
               (0.42, -0.055, 0.35), (0.435, -0.16, 0.08),
               (0.435, -0.55, 0.0)]
    segs = 480
    th_max = math.radians(58.0)
    verts, uvs = [], []
    for i in range(segs + 1):
        th = -th_max + 2 * th_max * i / segs
        rib_pos = WHEEL_RIB_N * th / (2 * math.pi)
        phase = rib_pos % 1.0
        # irregularidade: amplitude por estria (hash suave) + passo
        # levemente deformado; periodo longo, wrap invisivel a 15 px
        # ciclo 4: metade do contraste de estria do ciclo 3
        amp_var = 0.82 + 0.36 * (0.5 + 0.5 * math.sin(rib_pos * 2.399963))
        rib = 0.020 * amp_var * (0.5 + 0.5 * math.cos(
            WHEEL_RIB_N * th + 0.22 * math.sin(th * 23.0))) ** 0.8
        rib -= 0.0035 * math.exp(-((phase - 0.74) / 0.07) ** 2)
        for x, off, rib_f in profile:
            # estria mais funda nas bordas curvas, gasta no centro
            wear = 0.85 + 0.30 * min(1.0, abs(x) / 0.40)
            r = WHEEL_R + off + rib * rib_f * wear
            verts.append((x, r * math.sin(th), r * math.cos(th)))
            uvs.append((i / segs, x))
    faces = []
    np_ = len(profile)
    for i in range(segs):
        for j in range(np_ - 1):
            a = i * np_ + j
            faces.append((a, a + 1, a + 1 + np_, a + np_))
    mesh = bpy.data.meshes.new("roda")
    mesh.from_pydata(verts, [], faces)
    mesh.update()
    uv = mesh.uv_layers.new(name="UVMap")
    for loop in mesh.loops:
        uv.data[loop.index].uv = uvs[loop.vertex_index]
    for poly in mesh.polygons:
        poly.use_smooth = True
    return mesh

def make_wheel_material():
    """Creme opaco (albedo Dora #E9E6DC) sob luz quente; bordas
    laterais escurecendo (cilindro entrando na fenda, direita mais
    escura que a esquerda), extremidades escurecendo, afunilando e
    sumindo no alpha -- sem corte quadrado."""
    mat = bpy.data.materials.new("roda_creme")
    mat.use_nodes = True
    nt = mat.node_tree
    bsdf = principled(mat)
    bsdf.inputs['Roughness'].default_value = 0.50
    tc = nt.nodes.new('ShaderNodeTexCoord')
    sep = nt.nodes.new('ShaderNodeSeparateXYZ')
    nt.links.new(tc.outputs['Object'], sep.inputs['Vector'])

    def map_range(src, fmin, fmax, tmin, tmax):
        mr = nt.nodes.new('ShaderNodeMapRange')
        mr.inputs['From Min'].default_value = fmin
        mr.inputs['From Max'].default_value = fmax
        mr.inputs['To Min'].default_value = tmin
        mr.inputs['To Max'].default_value = tmax
        if hasattr(mr, 'clamp'):
            mr.clamp = True
        nt.links.new(src, mr.inputs['Value'])
        return mr.outputs['Result']

    def abs_of(src):
        n = nt.nodes.new('ShaderNodeMath'); n.operation = 'ABSOLUTE'
        nt.links.new(src, n.inputs[0])
        return n.outputs[0]

    def math2(op, a, b):
        n = nt.nodes.new('ShaderNodeMath'); n.operation = op
        nt.links.new(a, n.inputs[0])
        if isinstance(b, (int, float)):
            n.inputs[1].default_value = b
        else:
            nt.links.new(b, n.inputs[1])
        return n.outputs[0]

    absx = abs_of(sep.outputs['X'])
    absy = abs_of(sep.outputs['Y'])
    # base creme -> marrom escuro nas extremidades (afunda na fenda)
    end_f = map_range(absy, 1.95, 3.15, 0.0, 1.0)
    mix_end = nt.nodes.new('ShaderNodeMixRGB')
    mix_end.inputs[1].default_value = tuple(c * 1.65 for c in srgb('#F2E8D2')[:3]) + (1.0,)
    mix_end.inputs[2].default_value = tuple(c * 1.35 for c in srgb('#8A7358')[:3]) + (1.0,)
    nt.links.new(end_f, mix_end.inputs['Fac'])
    # bordas laterais escurecem (curvatura do cilindro)
    side_f = map_range(absx, 0.22, 0.435, 0.0, 0.78)
    mix_side = nt.nodes.new('ShaderNodeMixRGB')
    mix_side.inputs[2].default_value = tuple(c * 1.45 for c in srgb('#B89F78')[:3]) + (1.0,)
    nt.links.new(mix_end.outputs['Color'], mix_side.inputs[1])
    nt.links.new(side_f, mix_side.inputs['Fac'])
    # assimetria de luz: direita (x>0) um passo mais escura
    right_f = map_range(sep.outputs['X'], 0.04, 0.435, 0.0, 0.28)
    mix_right = nt.nodes.new('ShaderNodeMixRGB')
    mix_right.inputs[2].default_value = tuple(c * 1.45 for c in srgb('#A68B66')[:3]) + (1.0,)
    nt.links.new(mix_side.outputs['Color'], mix_right.inputs[1])
    nt.links.new(right_f, mix_right.inputs['Fac'])
    nt.links.new(mix_right.outputs['Color'], bsdf.inputs['Base Color'])
    # alpha: some nas extremidades E afunila a largura (sem corte reto)
    fade_y = map_range(absy, 2.62, 3.34, 1.0, 0.0)
    half_w = map_range(absy, 2.40, 3.30, 0.455, 0.26)
    taper = map_range(math2('SUBTRACT', half_w, absx), -0.02, 0.10, 0.0, 1.0)
    fade = math2('MULTIPLY', fade_y, taper)
    transp = nt.nodes.new('ShaderNodeBsdfTransparent')
    mixs = nt.nodes.new('ShaderNodeMixShader')
    out = nt.nodes['Material Output']
    nt.links.new(fade, mixs.inputs['Fac'])
    nt.links.new(transp.outputs[0], mixs.inputs[1])
    nt.links.new(bsdf.outputs[0], mixs.inputs[2])
    nt.links.new(mixs.outputs[0], out.inputs['Surface'])
    return mat

def render_wheel(out_path, samples):
    clear_scene()
    setup_world()
    setup_lights(1.0)
    mesh = wheel_mesh()
    mat = make_wheel_material()
    pitch_angle = 2 * math.pi / WHEEL_RIB_N
    # centro do circulo abaixo do painel: topo do arco saliente 1.49 unid
    z_center = -(WHEEL_R - 1.49)
    for frame in range(WHEEL_FRAMES):
        x, y = grid_pos(frame, 0, WHEEL_FRAMES, 1, WHEEL_CELL[0],
                        WHEEL_CELL[1], WHEEL_PX_PER_UNIT)
        obj = add_object(f"roda_{frame}", mesh, mat,
                         location=(x, y + WHEEL_Y_OFF, z_center))
        # fase da estria: frame k = k/9 do passo (loop perfeito)
        obj.rotation_euler = (frame * pitch_angle / WHEEL_FRAMES, 0, 0)
    add_shadow_catcher(WHEEL_FRAMES * WHEEL_CELL[0] / WHEEL_PX_PER_UNIT * 1.3,
                       WHEEL_CELL[1] / WHEEL_PX_PER_UNIT * 1.3)
    setup_camera(WHEEL_FRAMES * WHEEL_CELL[0], WHEEL_PX_PER_UNIT)
    setup_render(WHEEL_FRAMES * WHEEL_CELL[0], WHEEL_CELL[1], samples)
    bpy.context.scene.render.filepath = out_path
    finish_render(out_path, cell=WHEEL_CELL)
    apply_wheel_perspective(out_path)


def apply_wheel_perspective(path):
    """Cisalha cada frame da roda p/ casar com a fenda em perspectiva
    do fundo (ver WHEEL_SHEAR). Por celula (sem vazar entre frames),
    em alpha premultiplicado p/ nao criar halo; a sombra (alpha<250)
    desvanece nas bordas laterais da celula, pois o shear a empurra
    contra a borda direita no topo. Contrato inalterado: 9 frames
    64x320, centro da face no centro da celula (shear em torno de
    y=160), fase de estria intacta."""
    import numpy as np
    from PIL import Image
    im = Image.open(path).convert('RGBA')
    cw, ch = WHEEL_CELL
    yc = ch / 2.0
    out = Image.new('RGBA', im.size, (0, 0, 0, 0))
    # fade lateral so da sombra: 0 na borda -> 1 a 6 px dela
    xx = np.arange(cw, dtype=np.float64)
    edge = np.clip(np.minimum(xx, cw - 1 - xx) / 6.0, 0.0, 1.0)
    edge = edge * edge * (3.0 - 2.0 * edge)
    for frame in range(im.size[0] // cw):
        cell = im.crop((frame * cw, 0, (frame + 1) * cw, ch))
        arr = np.asarray(cell).astype(np.float64)
        arr[:, :, :3] *= arr[:, :, 3:4] / 255.0     # premultiplica
        pm = Image.fromarray(arr.astype(np.uint8), 'RGBA')
        # mapeamento inverso: x_src = x_dst - WHEEL_SHEAR * (y - yc)
        warped = pm.transform(
            (cw, ch), Image.AFFINE,
            (1.0, -WHEEL_SHEAR, WHEEL_SHEAR * yc, 0.0, 1.0, 0.0),
            resample=Image.BICUBIC)
        w = np.asarray(warped).astype(np.float64)
        al = w[:, :, 3:4] / 255.0
        w[:, :, :3] = np.where(al > 0.004,
                               w[:, :, :3] / np.maximum(al, 0.004), 0.0)
        shadow = w[:, :, 3] < 250.0
        w[:, :, 3] = np.where(shadow, w[:, :, 3] * edge[None, :],
                              w[:, :, 3])
        out.paste(Image.fromarray(np.clip(w, 0, 255).astype(np.uint8),
                                  'RGBA'), (frame * cw, 0))
    out.save(path, optimize=True)
    print(f"WHEEL_PERSPECTIVE_OK {path} shear={WHEEL_SHEAR}")



# ---------------------------------------------------------------- MODE
def make_mode_material(lit):
    """Botao MODE plano com luz: selecionado = lente laranja acesa
    (emissao como piloto, brilho contido); nao selecionado = fosco
    apagado quase preto. Sem relevo/inclinacao de rocker on/off."""
    mat = bpy.data.materials.new("mode_aceso" if lit else "mode_apagado")
    mat.use_nodes = True
    bsdf = principled(mat)
    if lit:
        bsdf.inputs['Base Color'].default_value = srgb('#6E2806')
        bsdf.inputs['Roughness'].default_value = 0.34
        bsdf.inputs['Coat Weight'].default_value = 0.35
        bsdf.inputs['Coat Roughness'].default_value = 0.22
        bsdf.inputs['Emission Color'].default_value = srgb('#F85A08')
        bsdf.inputs['Emission Strength'].default_value = 1.0
    else:
        bsdf.inputs['Base Color'].default_value = srgb('#1B1815')
        bsdf.inputs['Roughness'].default_value = 0.62
        bsdf.inputs['Coat Weight'].default_value = 0.05
        bsdf.inputs['Coat Roughness'].default_value = 0.4
    return mat


def render_mode(out_path, samples):
    """Contrato p/ Ciro: assets/mode_botao.png, 2 frames 180x84 lado
    a lado (mesmo quadro destino 90x42 dos rockers, corpo ~44x20):
    frame 0 = APAGADO (nao selecionado, fosco), frame 1 = ACESO
    (selecionado, emissao laranja + halo contido no alpha). Peca
    plana levemente chanfrada, SEM relevo/inclinacao de rocker.
    Texto MONO/POLY/UNISON continua desenhado pelo editor por cima
    (creme no aceso, cinza quente no apagado)."""
    clear_scene()
    setup_world()
    setup_lights(1.0)
    cell = ROCKER_CELL_H
    body = rounded_plate_mesh("mode_corpo", 1.92, 0.84, 0.0, 0.16, 0.10)
    lens = rounded_plate_mesh("mode_lente", 1.80, 0.72, 0.16, 0.21, 0.09)
    bezel = rounded_plate_mesh("mode_moldura", 2.02, 0.94, 0.0, 0.05, 0.08)
    mat_bezel = make_simple("mode_moldura_mat", '#100E0C', roughness=0.6)
    mat_body = make_simple("mode_corpo_mat", '#211D19', roughness=0.5,
                           coat=0.08)
    # halo contido do estado aceso (plano com alpha radial suave)
    halo = rounded_plate_mesh("mode_halo", 2.30, 1.16, 0.0, 0.01, 0.16)
    mat_halo = bpy.data.materials.new("mode_halo_mat")
    mat_halo.use_nodes = True
    nt = mat_halo.node_tree
    nt.nodes.clear()
    out = nt.nodes.new('ShaderNodeOutputMaterial')
    emit = nt.nodes.new('ShaderNodeEmission')
    emit.inputs['Color'].default_value = srgb('#E85A10')
    emit.inputs['Strength'].default_value = 0.55
    transp = nt.nodes.new('ShaderNodeBsdfTransparent')
    mixs = nt.nodes.new('ShaderNodeMixShader')
    tc = nt.nodes.new('ShaderNodeTexCoord')
    sep = nt.nodes.new('ShaderNodeSeparateXYZ')
    nt.links.new(tc.outputs['Object'], sep.inputs['Vector'])
    def _abs(src):
        n = nt.nodes.new('ShaderNodeMath'); n.operation = 'ABSOLUTE'
        nt.links.new(src, n.inputs[0]); return n.outputs[0]
    def _mr(src, a, b, c, d):
        n = nt.nodes.new('ShaderNodeMapRange')
        n.inputs['From Min'].default_value = a
        n.inputs['From Max'].default_value = b
        n.inputs['To Min'].default_value = c
        n.inputs['To Max'].default_value = d
        if hasattr(n, 'clamp'):
            n.clamp = True
        nt.links.new(src, n.inputs['Value']); return n.outputs['Result']
    fx = _mr(_abs(sep.outputs['X']), 0.80, 1.15, 0.30, 0.0)
    fy = _mr(_abs(sep.outputs['Y']), 0.30, 0.58, 1.0, 0.0)
    mul = nt.nodes.new('ShaderNodeMath'); mul.operation = 'MULTIPLY'
    nt.links.new(fx, mul.inputs[0]); nt.links.new(fy, mul.inputs[1])
    nt.links.new(mul.outputs[0], mixs.inputs['Fac'])
    nt.links.new(transp.outputs[0], mixs.inputs[1])
    nt.links.new(emit.outputs[0], mixs.inputs[2])
    nt.links.new(mixs.outputs[0], out.inputs['Surface'])
    for frame in range(2):
        lit = frame == 1
        x, y = grid_pos(frame, 0, 2, 1, cell[0], cell[1],
                        ROCKER_PX_PER_UNIT)
        grp = empty_at(f"mode_{frame}", (x, y - 0.06, 0.0))
        if lit:
            hobj = add_object("halo", halo, mat_halo, parent=grp,
                              location=(0, 0, 0.02))
            hobj.visible_shadow = False
        add_object(f"moldura_{frame}", bezel, mat_bezel, parent=grp)
        bobj = add_object(f"corpo_{frame}", body, mat_body, parent=grp,
                          location=(0, 0, 0.03))
        bev = bobj.modifiers.new("chanfro", 'BEVEL')
        bev.width = 0.03; bev.segments = 3; bev.limit_method = 'ANGLE'
        lobj = add_object(f"lente_{frame}", lens, make_mode_material(lit),
                          parent=grp, location=(0, 0, 0.03))
        bev2 = lobj.modifiers.new("chanfro", 'BEVEL')
        bev2.width = 0.025; bev2.segments = 3; bev2.limit_method = 'ANGLE'
    add_shadow_catcher(2 * cell[0] / ROCKER_PX_PER_UNIT * 1.3,
                       cell[1] / ROCKER_PX_PER_UNIT * 1.6)
    setup_camera(2 * cell[0], ROCKER_PX_PER_UNIT)
    setup_render(2 * cell[0], cell[1], samples)
    bpy.context.scene.render.filepath = out_path
    finish_render(out_path, cell=cell, shadow=(1.70, 0.60))


# ---------------------------------------------------------------- LEDs
LED_PX_PER_UNIT = 44.0


def make_glow_material():
    mat = bpy.data.materials.new("glow")
    mat.use_nodes = True
    nt = mat.node_tree
    nt.nodes.clear()
    out = nt.nodes.new('ShaderNodeOutputMaterial')
    emit = nt.nodes.new('ShaderNodeEmission')
    emit.inputs['Color'].default_value = srgb('#C81205')
    emit.inputs['Strength'].default_value = 0.20
    transp = nt.nodes.new('ShaderNodeBsdfTransparent')
    mixs = nt.nodes.new('ShaderNodeMixShader')
    tc = nt.nodes.new('ShaderNodeTexCoord')
    sep = nt.nodes.new('ShaderNodeSeparateXYZ')
    comb = nt.nodes.new('ShaderNodeCombineXYZ')
    length = nt.nodes.new('ShaderNodeVectorMath')
    length.operation = 'LENGTH'
    nt.links.new(tc.outputs['Object'], sep.inputs['Vector'])
    nt.links.new(sep.outputs['X'], comb.inputs['X'])
    nt.links.new(sep.outputs['Y'], comb.inputs['Y'])
    nt.links.new(comb.outputs['Vector'], length.inputs[0])
    ramp = nt.nodes.new('ShaderNodeMapRange')
    ramp.inputs['From Min'].default_value = 0.10
    ramp.inputs['From Max'].default_value = 0.62
    ramp.inputs['To Min'].default_value = 0.26
    ramp.inputs['To Max'].default_value = 0.0
    nt.links.new(length.outputs['Value'], ramp.inputs['Value'])
    nt.links.new(ramp.outputs['Result'], mixs.inputs['Fac'])
    nt.links.new(transp.outputs[0], mixs.inputs[1])
    nt.links.new(emit.outputs[0], mixs.inputs[2])
    nt.links.new(mixs.outputs[0], out.inputs['Surface'])
    return mat


def render_led(kind, out_path, samples):
    clear_scene()
    setup_world()
    setup_lights(1.0)
    bezel = lathe_mesh("aro_led", [
        (0.28, 0.01, 0.0), (0.395, 0.02, 0.0), (0.43, 0.07, 0.0),
        (0.42, 0.13, 0.0), (0.365, 0.155, 0.0), (0.305, 0.12, 0.0)],
        segments=96)
    lens = lathe_mesh("lente_led", [
        (0.001, 0.235, 0.0), (0.14, 0.225, 0.0), (0.24, 0.19, 0.0),
        (0.295, 0.13, 0.0), (0.305, 0.06, 0.0)], segments=96)
    glow = lathe_mesh("glow_led", [(0.001, 0.0, 0.0), (0.62, 0.0, 0.0)],
                      segments=64)
    mat_bezel = make_simple("aro_metal", '#6E7276', roughness=0.42,
                            metallic=0.9)
    if kind == 'overload':
        off = make_simple("lente_off", '#1E0806', roughness=0.32, coat=0.4)
        on = make_simple("lente_on", '#560D06', roughness=0.3, coat=0.6,
                         emission='#D01004', emission_strength=0.34)
    else:  # power
        off = make_simple("lente_off", '#240A07', roughness=0.32, coat=0.4)
        on = make_simple("lente_on", '#5E0E07', roughness=0.3, coat=0.6,
                         emission='#D01004', emission_strength=0.40)
    mat_glow = make_glow_material()
    for frame in range(2):
        x, y = grid_pos(frame, 0, 2, 1, LED_CELL[0], LED_CELL[1],
                        LED_PX_PER_UNIT)
        grp = empty_at(f"led_{frame}", (x, y - 0.04, 0.0))
        add_object(f"aro_{frame}", bezel, mat_bezel, parent=grp)
        add_object(f"lente_{frame}", lens, off if frame == 0 else on,
                   parent=grp)
        if frame == 1:
            g = add_object("glow", glow, mat_glow, parent=grp,
                           location=(0, 0, 0.03))
            g.visible_shadow = False
    add_shadow_catcher(2 * LED_CELL[0] / LED_PX_PER_UNIT * 1.3,
                       LED_CELL[1] / LED_PX_PER_UNIT * 1.6)
    setup_camera(2 * LED_CELL[0], LED_PX_PER_UNIT)
    setup_render(2 * LED_CELL[0], LED_CELL[1], samples)
    bpy.context.scene.render.filepath = out_path
    finish_render(out_path, cell=LED_CELL)



# ---------------------------------------------------------------- main
def main():
    argv = sys.argv[sys.argv.index('--') + 1:] if '--' in sys.argv else []
    ap = argparse.ArgumentParser()
    ap.add_argument('--only', default=None)
    ap.add_argument('--samples', type=int, default=128)
    ap.add_argument('--outdir', default=os.path.join(ROOT, 'assets'))
    ap.add_argument('--test', action='store_true')
    ap.add_argument('--preview', action='store_true')
    args = ap.parse_args(argv)
    os.makedirs(args.outdir, exist_ok=True)
    if args.preview:
        make_preview(args.outdir)
        return
    jobs = []
    for kind in ('continuo', 'seletor', 'frequency'):
        for variant, suffix in ((0, ''), (1, '_b')):
            jobs.append((f'knob_{kind}{suffix}',
                         lambda k=kind, v=variant, suf=suffix: render_knob(
                             k, os.path.join(args.outdir,
                                             f'knob_{k}{suf}.png'),
                             args.samples, test=args.test, variant=v)))
    for color in ROCKER_COLORS:
        for orient in ('h', 'v'):
            jobs.append((f'rocker_{color}_{orient}',
                         lambda c=color, o=orient: render_rocker(
                             c, o, os.path.join(
                                 args.outdir, f'rocker_{c}_{o}.png'),
                             args.samples)))
    jobs.append(('roda', lambda: render_wheel(
        os.path.join(args.outdir, 'roda.png'), args.samples)))
    jobs.append(('mode_botao', lambda: render_mode(
        os.path.join(args.outdir, 'mode_botao.png'), args.samples)))
    for kind in ('overload', 'power'):
        jobs.append((f'led_{kind}',
                     lambda k=kind: render_led(
                         k, os.path.join(args.outdir, f'led_{k}.png'),
                         args.samples)))
    for name, fn in jobs:
        if args.only and args.only != name:
            continue
        print(f"=== {name} samples={args.samples} test={args.test}")
        fn()


def make_preview(outdir):
    """Folha de contato ciclo 3: (1) escala de uso real sobre o fundo
    atual (knob continuo D40, seletor D45, FREQUENCY D50, rocker corpo
    ~44x20 desenhado 90x42, roda 26x124 nas fendas); (2) zoom 2-3x dos
    mesmos sprites, variantes A/B e os dois frames de cada rocker.
    Roda dentro do Blender (--preview) usando PIL."""
    from PIL import Image, ImageDraw, ImageFont
    W = 1680
    bg_col = (22, 19, 17, 255)

    def font(size):
        for path in ('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',):
            try:
                return ImageFont.truetype(path, size)
            except Exception:
                pass
        return ImageFont.load_default()

    def load(name):
        return Image.open(os.path.join(outdir, name)).convert('RGBA')

    def frame(im, idx, cw, ch):
        col, row = idx % (im.width // cw), idx // (im.width // cw)
        return im.crop((col * cw, row * ch, (col + 1) * cw, (row + 1) * ch))

    canvas = Image.new('RGBA', (W, 7200), bg_col)
    draw = ImageDraw.Draw(canvas)
    draw.text((24, 16), "Mr. M - sprites 3D dos controles (Vera, ciclo 5: switches gangorra render final 512 samples; knobs/MODE/roda congelados)",
              fill=(235, 225, 205), font=font(30))
    draw.text((24, 56), "1) ESCALA DE USO REAL sobre o fundo atual "
              "(continuo D40, seletor D45, FREQUENCY D50, rocker 90x42, roda 26x124, face ~14,2 = ~74% do vazio da fenda (Otto ciclo 4))",
              fill=(220, 210, 195), font=font(21))

    fundo = Image.open(os.path.join(ROOT, 'assets', 'fundo.png')).convert('RGBA')
    fundo = fundo.resize((1280, 824), Image.LANCZOS)
    crop = fundo.crop((30, 55, 1250, 770))
    bx, by = 24, 92
    canvas.alpha_composite(crop, (bx, by))

    def paste_center(fr, cx, cy, w, h=None):
        h = h or round(fr.height * w / fr.width)
        canvas.alpha_composite(fr.resize((w, h), Image.LANCZOS),
                               (round(bx + cx - w / 2), round(by + cy - h / 2)))

    # fileira de knobs alternando variantes A/B (anti-clone) e angulos
    kinds = [('continuo', 40), ('continuo_b', 40), ('seletor', 45),
             ('seletor_b', 45), ('frequency', 50), ('frequency_b', 50),
             ('continuo', 40), ('continuo_b', 40)]
    for j, (kind, diam) in enumerate(kinds):
        im = load(f'knob_{kind}.png')
        paste_center(frame(im, (6, 18, 24, 30, 24, 36, 42, 12)[j], 192, 192),
                     150 + j * 135, 120, round(diam / 0.62))
    # rockers horizontais: os dois frames de cada cor, escala real
    for j, color in enumerate(('laranja', 'azul', 'branco', 'preto')):
        im = load(f'rocker_{color}_h.png')
        for f in (0, 1):
            paste_center(frame(im, f, 180, 84), 150 + f * 120, 202 + j * 37, 90, 42)
        draw.text((bx + 300, by + 192 + j * 37), color,
                  fill=(200, 190, 170), font=font(17))
    draw.text((bx + 60, by + 178), "rocker h frame0/frame1 (esq/dir LEVANTADA)",
              fill=(200, 190, 170), font=font(17))
    # verticais: WHITE/PINK (azul) e POWER (preto), os dois frames
    for j, color in enumerate(('azul', 'preto', 'laranja')):
        im = load(f'rocker_{color}_v.png')
        for f in (0, 1):
            paste_center(frame(im, f, 84, 180), 540 + j * 150 + f * 62, 262, 42, 90)
        draw.text((bx + 500 + j * 150, by + 315), f"{color} v",
                  fill=(200, 190, 170), font=font(17))
    draw.text((bx + 500, by + 178), "vertical frame0/frame1 (sup/inf LEVANTADA)",
              fill=(200, 190, 170), font=font(17))
    # rodas nas fendas do painel esquerdo do fundo (centros aprox. da cena)
    roda = load('roda.png')
    for j, cx in enumerate((102, 158)):
        paste_center(frame(roda, j * 4, 64, 320), cx - 30, 590 - 55, 26, 124)
    # LEDs escala real
    paste_center(frame(load('led_overload.png'), 0, 64, 64), 1020, 230, 24, 24)
    paste_center(frame(load('led_power.png'), 1, 64, 64), 1080, 230, 24, 24)
    draw.text((bx + 980, by + 255), "LEDs", fill=(200, 190, 170), font=font(17))

    y = by + crop.height + 30
    draw.text((24, y), "2) ZOOM (knobs ~1,6x do sprite; rockers 3x; roda 2x)",
              fill=(220, 210, 195), font=font(21))
    y += 40
    for kind in ('continuo', 'continuo_b', 'seletor', 'seletor_b',
                 'frequency', 'frequency_b'):
        im = load(f'knob_{kind}.png')
        draw.text((24, y + 120), kind, fill=(180, 170, 155), font=font(20))
        for j, idx in enumerate((0, 12, 24, 36, 48)):
            fr = frame(im, idx, 192, 192).resize((300, 300), Image.LANCZOS)
            canvas.alpha_composite(fr, (230 + j * 292, y))
        y += 312
    for color in ('laranja', 'azul', 'branco', 'preto'):
        draw.text((24, y + 60), color, fill=(180, 170, 155), font=font(20))
        imh = load(f'rocker_{color}_h.png').resize((1080, 252), Image.LANCZOS)
        canvas.alpha_composite(imh, (190, y))
        imv = load(f'rocker_{color}_v.png').resize((252, 540), Image.LANCZOS)
        canvas.alpha_composite(imv, (1330, y))
        y += 262
    y += 290
    draw.text((24, y + 200), "roda frames 0/3/6", fill=(180, 170, 155),
              font=font(20))
    for j, idx in enumerate((0, 3, 6)):
        fr = frame(roda, idx, 64, 320).resize((128, 640), Image.LANCZOS)
        canvas.alpha_composite(fr, (260 + j * 170, y))
    for j, kind in enumerate(('overload', 'power')):
        draw.text((850, y + 60 + j * 200), kind, fill=(180, 170, 155),
                  font=font(20))
        im = load(f'led_{kind}.png').resize((384, 192), Image.LANCZOS)
        canvas.alpha_composite(im, (1010, y + j * 200))
    y += 680
    draw.text((24, y), "3) CLOSE GRANDE knobs (relevos das fotos) e switches ON/OFF (4x)",
              fill=(220, 210, 195), font=font(24))
    y += 46
    draw.text((24, y), "KNOBS continuo lobado / seletor chicken-head / FREQUENCY (A e B, linha branca lateral)",
              fill=(200, 190, 170), font=font(20))
    y += 34
    for j, kind in enumerate(('continuo', 'seletor', 'frequency',
                              'continuo_b', 'seletor_b', 'frequency_b')):
        im = load(f'knob_{kind}.png')
        big = frame(im, 24, 192, 192).resize((256, 256), Image.LANCZOS)
        canvas.alpha_composite(big, (24 + j * 272, y))
        draw.text((24 + j * 272 + 60, y + 260), kind,
                  fill=(180, 170, 155), font=font(17))
    y += 300
    draw.text((24, y), "SWITCHES ON/OFF lado a lado (sombra denuncia o lado selecionado)",
              fill=(200, 190, 170), font=font(20))
    y += 34
    # MONO/POLY/UNISON botoes com luz: aceso frame1, apagado frame0
    draw.text((24, y), "MODE botoes com luz (MONO aceso / POLY e UNISON apagados, sem relevo on/off)",
              fill=(200, 190, 170), font=font(20))
    y += 34
    for j, (label, color, fr_idx) in enumerate((('MONO', 'mode', 1),
                                                ('POLY', 'mode', 0),
                                                ('UNISON', 'mode', 0))):
        im = load('mode_botao.png')
        big = frame(im, fr_idx, 180, 84).resize((720, 336), Image.LANCZOS)
        canvas.alpha_composite(big, (24 + j * 560, y))
        tw = draw.textlength(label, font=font(44))
        draw.text((24 + j * 560 + (720 - tw) / 2, y + 138), label,
                  fill=(245, 238, 225), font=font(44))
    y += 356
    # GLIDE/DECAY brancos os dois estados
    draw.text((24, y), "GLIDE/DECAY (branco, frame0 esq. / frame1 dir. levantada)",
              fill=(200, 190, 170), font=font(20))
    y += 34
    im = load('rocker_branco_h.png')
    for f, label in enumerate(('GLIDE', 'DECAY')):
        canvas.alpha_composite(frame(im, f, 180, 84).resize((720, 336),
                               Image.LANCZOS), (24 + f * 760, y))
        draw.text((70 + f * 760, y + 6), label, fill=(200, 190, 170),
                  font=font(40))
    y += 356
    # WHITE/PINK e POWER verticais, os dois frames lado a lado
    draw.text((24, y), "WHITE/PINK (azul v, sup/inf)   POWER (preto v, sup/inf)",
              fill=(200, 190, 170), font=font(20))
    y += 34
    for j, color in enumerate(('azul', 'preto')):
        imv = load(f'rocker_{color}_v.png')
        for f in (0, 1):
            canvas.alpha_composite(frame(imv, f, 84, 180).resize((336, 720),
                                   Image.LANCZOS),
                                   (24 + j * 760 + f * 380, y))
    y += 740
    canvas = canvas.crop((0, 0, W, y)).convert('RGB')
    out = os.path.join(ROOT, 'docs', '3d-sprites-preview.png')
    canvas.save(out, optimize=True)
    print(f"PREVIEW_OK {out} {canvas.size} {os.path.getsize(out) // 1024} KiB")

if __name__ == '__main__':
    main()

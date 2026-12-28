#!/usr/bin/env python3
"""Switches Opcao A (aprovada por Gabriel em 27/12/2026 21h07):
WHITE/PINK girado -- mesmo desenho e angulo, tamanho original.

Os sprites horizontais (rocker_<cor>_h.png) sao derivados dos
verticais atuais (rocker_<cor>_v.png, o desenho do WHITE/PINK que
ele achou perfeito), girando cada frame 90 graus anti-horario:

  frame vertical 0 (ponta superior levantada) -> ponta esquerda
  levantada = OFF (frame horizontal 0)
  frame vertical 1 (ponta inferior levantada) -> ponta direita
  levantada = ON (frame horizontal 1)

Isso mantem o contrato de frames do editor (frame 0 = primeira
ponta levantada, frame 1 = segunda) e o quadro destino 90x42
(sprite 180x84 por frame), sem aumentar a peca. Os verticais
(WHITE/PINK, OSC.3 CONTROL, POWER) nao sao tocados.

Uso: python3 tools/switches_opcao_a.py
Regenera assets/rocker_{azul,laranja,branco,preto}_h.png e os
respectivos .b64 (assets versionados como texto p/ o push)."""
import base64
import os

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
COLORS = ("azul", "laranja", "branco", "preto")


def horizontal_from_vertical(vertical_path):
    """168x180 (2 frames 84x180) -> 360x84 (2 frames 180x84)."""
    v = Image.open(vertical_path).convert("RGBA")
    assert v.size == (168, 180), (vertical_path, v.size)
    out = Image.new("RGBA", (360, 84), (0, 0, 0, 0))
    for i in range(2):
        frame = v.crop((i * 84, 0, i * 84 + 84, 180))
        frame = frame.transpose(Image.ROTATE_90)  # anti-horario
        assert frame.size == (180, 84)
        out.alpha_composite(frame, (i * 180, 0))
    return out


def main():
    for color in COLORS:
        src = os.path.join(ROOT, "assets", f"rocker_{color}_v.png")
        dst = os.path.join(ROOT, "assets", f"rocker_{color}_h.png")
        horizontal_from_vertical(src).save(dst)
        with open(dst, "rb") as f:
            data = f.read()
        with open(dst + ".b64", "wb") as f:
            f.write(base64.b64encode(data))
        print(dst, len(data), "bytes")


if __name__ == "__main__":
    main()

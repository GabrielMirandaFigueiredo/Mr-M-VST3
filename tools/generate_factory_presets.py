#!/usr/bin/env python3
"""Gera Source/FactoryPresets.h a partir de docs/presets-fabrica.json.

O banco de fabrica vai EMBUTIDO no binario (sem arquivo externo p/
perder na instalacao). Rode de novo se o JSON mudar:

    python3 tools/generate_factory_presets.py
"""
import json
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
SRC = ROOT / "docs" / "presets-fabrica.json"
OUT = ROOT / "Source" / "FactoryPresets.h"


def cpp_str(s: str) -> str:
    # String literal UTF-8 com escapes minimos (aspas, barra, controle).
    out = []
    for ch in s:
        if ch == '"':
            out.append('\\"')
        elif ch == "\\":
            out.append("\\\\")
        elif ord(ch) < 0x20:
            out.append("\\x%02x" % ord(ch))
        else:
            out.append(ch)
    return '"' + "".join(out) + '"'


def main() -> None:
    data = json.loads(SRC.read_text(encoding="utf-8"))
    presets = data["presets"]
    lines = [
        "#pragma once",
        "",
        "// GERADO por tools/generate_factory_presets.py a partir de",
        "// docs/presets-fabrica.json -- nao edite na mao; edite o JSON e",
        f"// rode o gerador. Banco de fabrica embutido no binario ({len(presets)} presets,",
        "// todos os 48 IDs do APVTS; choices/bools como numero).",
        "",
        "namespace mrm::factory {",
        "",
        "struct FactoryPreset {",
        "    const char* name;",
        "    const char* category;",
        "    const char* reference;",
        "    const char* description;",
        "    // Pares (id do parametro, valor desnormalizado).",
        "    const char* paramIds[48];",
        "    double paramValues[48];",
        "};",
        "",
        f"inline constexpr int kCount = {len(presets)};",
        "inline constexpr FactoryPreset kPresets[kCount] = {",
    ]
    for p in presets:
        params = p["params"]
        assert len(params) == 48, (p["name"], len(params))
        ids = ", ".join(cpp_str(k) for k in params)
        vals = ", ".join(
            "1.0" if v is True else "0.0" if v is False else repr(float(v))
            for v in params.values()
        )
        lines.append("    {")
        lines.append(f"        {cpp_str(p['name'])}, {cpp_str(p['category'])},")
        lines.append(f"        {cpp_str(p['reference'])},")
        lines.append(f"        {cpp_str(p['description'])},")
        lines.append(f"        {{{ids}}},")
        lines.append(f"        {{{vals}}},")
        lines.append("    },")
    lines += ["};", "", "}  // namespace mrm::factory", ""]
    OUT.write_text("\n".join(lines), encoding="utf-8")
    print(f"{OUT}: {len(presets)} presets")


if __name__ == "__main__":
    main()

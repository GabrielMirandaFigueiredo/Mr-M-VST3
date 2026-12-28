cmake_minimum_required(VERSION 3.22)
project(MrM VERSION 0.7.4 LANGUAGES C CXX)

# Fonte unica da versao: o workflow de instaladores pode ler
# build/version.txt em vez de duplicar o numero em MRM_VERSION.
configure_file(version.txt.in ${CMAKE_BINARY_DIR}/version.txt @ONLY)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()
if(MSVC)
    # Runtime embutido: o .vst3 funciona sem instalar o VC++ Redistributable.
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# Assets binarios versionados como .b64 (texto): o conector de push do
# GitHub so aceita UTF-8. Decodifica p/ build/assets na configuracao.
find_program(MRM_PYTHON NAMES python3 python REQUIRED)
set(MRM_ASSET_FILES
    fundo.jpg knob_continuo.png knob_continuo_b.png knob_seletor.png
    knob_seletor_b.png knob_frequency.png knob_frequency_b.png
    rocker_laranja_h.png rocker_laranja_v.png rocker_azul_h.png
    rocker_azul_v.png rocker_branco_h.png rocker_branco_v.png
    rocker_preto_h.png rocker_preto_v.png roda.png mode_botao.png
    led_overload.png led_power.png
    icon/icon-512.png icon/icon-32.png icon/mr-m.ico
    icon/hicolor/16x16/apps/mr-m.png icon/hicolor/24x24/apps/mr-m.png
    icon/hicolor/32x32/apps/mr-m.png icon/hicolor/48x48/apps/mr-m.png
    icon/hicolor/64x64/apps/mr-m.png icon/hicolor/128x128/apps/mr-m.png
    icon/hicolor/256x256/apps/mr-m.png icon/hicolor/512x512/apps/mr-m.png)
foreach(asset IN LISTS MRM_ASSET_FILES)
    set(src "${CMAKE_CURRENT_SOURCE_DIR}/assets/${asset}")
    set(dst "${CMAKE_BINARY_DIR}/assets/${asset}")
    if(EXISTS "${src}.b64" AND NOT EXISTS "${src}")
        get_filename_component(dst_dir "${dst}" DIRECTORY)
        file(MAKE_DIRECTORY "${dst_dir}")
        execute_process(
            COMMAND "${MRM_PYTHON}" -c
                "import base64,sys; open(sys.argv[2],'wb').write(base64.b64decode(open(sys.argv[1],'rb').read()))"
                "${src}.b64" "${dst}"
            RESULT_VARIABLE decode_rc)
        if(NOT decode_rc EQUAL 0)
            message(FATAL_ERROR "Falha ao decodificar ${src}.b64")
        endif()
    elseif(EXISTS "${src}")
        configure_file("${src}" "${dst}" COPYONLY)
    else()
        message(FATAL_ERROR "Asset ausente: ${src} (nem .b64)")
    endif()
endforeach()
set(MRM_ASSETS_DIR "${CMAKE_BINARY_DIR}/assets")


include(FetchContent)
FetchContent_Declare(
    JUCE
    URL https://github.com/juce-framework/JUCE/archive/refs/tags/8.0.9.tar.gz)
FetchContent_MakeAvailable(JUCE)


if(APPLE)
    set(MRM_FORMATS VST3 AU Standalone)
else()
    set(MRM_FORMATS VST3 Standalone)
endif()

# Check for Updates faz HTTPS p/ a API do GitHub. Windows/macOS usam a
# rede nativa do JUCE; no Linux, JUCE_USE_CURL=1 exigiria headers do
# libcurl na compilacao, entao o editor carrega o libcurl do sistema
# via dlopen em runtime (sem linkar, sem dependencia nova no pacote).
juce_add_plugin(MrM
    # Fabricante exibido na DAW (decisao do Gabriel, ciclo 5):
    # "Yaguarete Audio" com acento no nome de exibicao.
    COMPANY_NAME "Yaguareté Audio"
    # NAO mudar: o CID VST3 e a identidade AU derivam de
    # PLUGIN_MANUFACTURER_CODE + PLUGIN_CODE (Gabr/Mnmg), nao do
    # COMPANY_NAME. Manter os codigos = projetos antigos carregam.
    PLUGIN_MANUFACTURER_CODE Gabr
    PLUGIN_CODE Mnmg
    # Sem isto o JUCE derivaria o bundle id do COMPANY_NAME
    # (com.Yaguarete Audio.MrM, com espaco/acento e invalido).
    # Fixo no valor historico p/ preservar identidade no macOS.
    BUNDLE_ID "com.Gabriel.MrM"
    FORMATS ${MRM_FORMATS}
    PRODUCT_NAME "Mr. M"
    # Icone do standalone (ciclo 5, conceito C refinado; assets finais
    # commitados, gerados por tools/render_icon_final.py fora do CI).
    # ICON_BIG: master 512; ICON_SMALL: variante dedicada 32 (sem texto
    # da marca, logo >=0,875). O JUCE gera .ico (Windows) e .icns
    # (macOS) a partir destas duas imagens — conferir as entradas no
    # artefato do build; o .ico/.icns multi-tamanho com rendicoes
    # distintas por tamanho fica em assets/icon/mr-m.ico/.icns e e o
    # usado nos atalhos do instalador Windows.
    ICON_BIG "${MRM_ASSETS_DIR}/icon/icon-512.png"
    ICON_SMALL "${MRM_ASSETS_DIR}/icon/icon-32.png"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    # IS_SYNTH ja adiciona "Instrument"; aqui so "Synth" p/ nao duplicar.
    VST3_CATEGORIES "Synth"
    COPY_PLUGIN_AFTER_BUILD FALSE)

juce_generate_juce_header(MrM)

# Assets 3D (equipe Otto/Vera/Luzia/Dora, docs/3d-agente-*.md): fundo
# renderizado + filmstrips/sprites com alpha, embutidos via BinaryData.
# O fundo entra como JPEG q92 4:4:4 (assets/fundo.jpg, ~0,62 MB; o PNG
# fonte assets/fundo.png tem 6,2 MB e fica no repo como master, fora do
# binario). Sprites PNG com alpha entram como estao (qualidade primeiro).
juce_add_binary_data(MrMAssets
    HEADER_NAME BinaryData.h
    NAMESPACE BinaryData
    SOURCES
        ${MRM_ASSETS_DIR}/fundo.jpg
        ${MRM_ASSETS_DIR}/knob_continuo.png
        ${MRM_ASSETS_DIR}/knob_continuo_b.png
        ${MRM_ASSETS_DIR}/knob_seletor.png
        ${MRM_ASSETS_DIR}/knob_seletor_b.png
        ${MRM_ASSETS_DIR}/knob_frequency.png
        ${MRM_ASSETS_DIR}/knob_frequency_b.png
        ${MRM_ASSETS_DIR}/rocker_laranja_h.png
        ${MRM_ASSETS_DIR}/rocker_laranja_v.png
        ${MRM_ASSETS_DIR}/rocker_azul_h.png
        ${MRM_ASSETS_DIR}/rocker_azul_v.png
        ${MRM_ASSETS_DIR}/rocker_branco_h.png
        ${MRM_ASSETS_DIR}/rocker_branco_v.png
        ${MRM_ASSETS_DIR}/rocker_preto_h.png
        ${MRM_ASSETS_DIR}/rocker_preto_v.png
        ${MRM_ASSETS_DIR}/roda.png
        ${MRM_ASSETS_DIR}/mode_botao.png
        ${MRM_ASSETS_DIR}/led_overload.png
        ${MRM_ASSETS_DIR}/led_power.png)

target_sources(MrM PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
    Source/Engine.h
    Source/FactoryPresets.h
    Source/Presets.h
    Source/UpdateChecker.h
    Source/JsonMini.h)

target_compile_definitions(MrM PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(MrM
    PRIVATE juce::juce_audio_utils MrMAssets
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)

# Ferramentas sem JUCE: testes do motor e renderizacao de demos em WAV.
option(MRM_BUILD_TOOLS "Build engine tests and demo renderer" ON)
if(MRM_BUILD_TOOLS)
    enable_testing()
    add_executable(engine_test tests/engine_test.cpp)
    target_include_directories(engine_test PRIVATE Source)
    add_test(NAME engine COMMAND engine_test)

    add_executable(render_demo tools/render_demo.cpp)
    target_include_directories(render_demo PRIVATE Source)

    add_executable(snapshot tools/snapshot.cpp
        Source/PluginProcessor.cpp Source/PluginEditor.cpp)
    target_link_libraries(snapshot PRIVATE juce::juce_audio_utils MrMAssets)
    target_compile_definitions(snapshot PRIVATE
        JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0
        JUCE_STANDALONE_APPLICATION=1 JUCE_MODAL_LOOPS_PERMITTED=1
        # Mesma fonte unica de versao do plugin (project VERSION).
        JucePlugin_VersionString="${PROJECT_VERSION}")

    # Testes da frente editor: presets de fabrica (render medido),
    # presets do usuario, update checker (fixture local), janela
    # redimensionavel/hit-test. Precisa de display p/ o editor (xvfb).
    add_executable(editor_test tests/editor_test.cpp
        Source/PluginProcessor.cpp Source/PluginEditor.cpp)
    target_link_libraries(editor_test PRIVATE juce::juce_audio_utils MrMAssets)
    target_compile_definitions(editor_test PRIVATE
        JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0
        JUCE_STANDALONE_APPLICATION=1 JUCE_MODAL_LOOPS_PERMITTED=1
        JucePlugin_VersionString="${PROJECT_VERSION}")
    add_test(NAME editor COMMAND editor_test)
endif()

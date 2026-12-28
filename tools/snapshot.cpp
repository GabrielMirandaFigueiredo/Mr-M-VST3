// Renderiza a interface do plugin para PNG (conferencia visual sem DAW).
// Uso: snapshot <saida.png> [mode 0/1/2] [largura] [flip]
//   flip inverte todos os parametros booleanos (close ON/OFF dos
//   rockers lado a lado, ciclo 4); mode continua o do argumento.
//   largura padrao 1280 (canvas logico 1280x796 = barra 36 + painel 760);
//   outras larguras conferem a janela redimensionavel (0,65x-1,6x).
// Precisa de display; use xvfb-run no Linux.
#include "../Source/PluginEditor.h"
#include "../Source/PluginProcessor.h"
#include <cmath>
#include <cstdlib>

int main(int argc, char** argv) {
    juce::ScopedJuceInitialiser_GUI gui;
    MrMProcessor processor;
    processor.prepareToPlay(48000.0, 512);
    if (argc > 2)
        if (auto* param = processor.apvts.getParameter("mode"))
            param->setValueNotifyingHost(std::atoi(argv[2]) / 2.0f);
    if (argc > 4 && juce::String(argv[4]) == "flip")
        for (auto* param : processor.getParameters())
            if (auto* bp = dynamic_cast<juce::AudioParameterBool*>(param))
                bp->setValueNotifyingHost(bp->get() ? 0.0f : 1.0f);
    const int width = argc > 3 ? std::atoi(argv[3]) : MrMEditor::kLogicalWidth;
    const int height = (int)std::round(
        (double)width * MrMEditor::kLogicalHeight / MrMEditor::kLogicalWidth);
    MrMEditor editor(processor);
    if (argc > 4 && juce::String(argv[4]) == "settings")
        editor.openSettings();
    editor.setBounds(0, 0, width, height);
    editor.resized();

    juce::Image image(juce::Image::RGB, width, height, true);
    {
        juce::Graphics g(image);
        editor.paintEntireComponent(g, true);
    }
    juce::File out = juce::File::getCurrentWorkingDirectory()
                         .getChildFile(argc > 1 ? argv[1] : "painel.png");
    out.deleteFile();
    juce::FileOutputStream stream(out);
    if (!stream.openedOk()) return 1;
    juce::PNGImageFormat png;
    return png.writeImageToStream(image, stream) ? 0 : 1;
}

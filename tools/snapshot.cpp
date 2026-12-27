// Renderiza a interface do plugin para PNG (conferencia visual sem DAW).
// Uso: snapshot <saida.png>   (precisa de display; use xvfb-run no Linux)
#include "../Source/PluginEditor.h"
#include "../Source/PluginProcessor.h"
#include <cstdlib>

int main(int argc, char** argv) {
    juce::ScopedJuceInitialiser_GUI gui;
    MrMProcessor processor;
    processor.prepareToPlay(48000.0, 512);
    // Uso: snapshot <saida.png> [mode 0/1/2]
    if (argc > 2)
        if (auto* param = processor.apvts.getParameter("mode"))
            param->setValueNotifyingHost(std::atoi(argv[2]) / 2.0f);
    MrMEditor editor(processor);
    editor.setBounds(0, 0, 1280, 760);
    editor.resized();

    juce::Image image(juce::Image::RGB, 1280, 760, true);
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

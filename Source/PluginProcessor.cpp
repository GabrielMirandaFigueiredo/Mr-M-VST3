#include "PluginProcessor.h"
#include "PluginEditor.h"

using namespace juce;

namespace {
std::unique_ptr<AudioParameterFloat> floatParam(const char* id, const char* name,
                                                float min, float max, float def,
                                                float skew = 1.0f,
                                                int versionHint = 1) {
    return std::make_unique<AudioParameterFloat>(
        ParameterID{id, versionHint}, name,
        NormalisableRange<float>(min, max, 0.0f, skew), def);
}
std::unique_ptr<AudioParameterBool> boolParam(const char* id, const char* name, bool def,
                                              int versionHint = 1) {
    return std::make_unique<AudioParameterBool>(ParameterID{id, versionHint}, name, def);
}
std::unique_ptr<AudioParameterChoice> choiceParam(const char* id, const char* name,
                                                  StringArray choices, int def,
                                                  int versionHint = 1) {
    return std::make_unique<AudioParameterChoice>(ParameterID{id, versionHint}, name, choices, def);
}
}  // namespace

AudioProcessorValueTreeState::ParameterLayout MrMProcessor::createLayout() {
    AudioProcessorValueTreeState::ParameterLayout layout;
    const StringArray waves{"Triangle", "Tri/Saw", "Sawtooth", "Square", "Pulse 29%", "Pulse 15%"};
    // No osc 3 a posicao 2 e serra invertida, como no original.
    const StringArray waves3{"Triangle", "Reverse Saw", "Sawtooth", "Square", "Pulse 29%", "Pulse 15%"};
    const StringArray ranges{"LO", "32'", "16'", "8'", "4'", "2'"};

    // Controllers
    layout.add(floatParam("tune", "Tune (cents)", -250.0f, 250.0f, 0.0f));
    layout.add(floatParam("glide", "Glide (s)", 0.0f, 10.0f, 0.05f, 0.2f));
    layout.add(boolParam("glideOn", "Glide On", false));
    // MODULATION MIX mistura as fontes: 0 = osc 3, 1 = noise.
    // A quantidade de modulacao vem da mod wheel (0 = nada).
    layout.add(floatParam("modMix", "Modulation Mix", 0.0f, 1.0f, 0.0f));
    // Sem LFO dedicado e sem skin, inclusive na automacao: quem modula e o
    // osc 3. Estado antigo com "lfoRate"/"skin" carrega sem quebrar: o
    // APVTS ignora IDs desconhecidos ao restaurar (verificado no ciclo 2).
    layout.add(boolParam("oscModOn", "Oscillator Modulation", false));
    layout.add(boolParam("osc3Control", "Osc-3 Keyboard Control", true));

    // Oscillator bank
    for (int i = 1; i <= 3; ++i) {
        auto n = String(i);
        layout.add(choiceParam(("wave" + n).toRawUTF8(), ("Osc " + n + " Waveform").toRawUTF8(),
                               i == 3 ? waves3 : waves, 2));
        layout.add(choiceParam(("range" + n).toRawUTF8(), ("Osc " + n + " Range").toRawUTF8(), ranges, i == 3 ? 3 : 2));
        if (i > 1)
            layout.add(floatParam(("detune" + n).toRawUTF8(), ("Osc " + n + " Frequency (cents)").toRawUTF8(),
                                  -700.0f, 700.0f, i == 2 ? 6.0f : 0.0f));
    }

    // Mixer
    for (int i = 1; i <= 3; ++i) {
        auto n = String(i);
        layout.add(floatParam(("level" + n).toRawUTF8(), ("Osc " + n + " Volume").toRawUTF8(),
                              0.0f, 1.0f, i == 3 ? 0.0f : 0.8f));
        layout.add(boolParam(("on" + n).toRawUTF8(), ("Osc " + n + " On").toRawUTF8(), i != 3));
    }
    // Id "drive" mantido (estado/automacao/editor), mas e o volume do
    // external input (0-10, como no painel): alimenta a entrada de audio
    // externa e, sem sinal externo, o feedback da saida (truque classico).
    // Saturacao emerge dos niveis do mixer; nao ha knob de drive.
    layout.add(floatParam("drive", "External Input Volume", 0.0f, 10.0f, 0.0f));
    layout.add(floatParam("noiseLevel", "Noise Volume", 0.0f, 1.0f, 0.0f));
    layout.add(boolParam("noiseOn", "Noise On", false));
    layout.add(boolParam("noisePink", "Noise Pink (off = White)", false));

    // Modifiers - filter
    layout.add(floatParam("cutoff", "Cutoff Frequency (Hz)", 10.0f, 20000.0f, 900.0f, 0.22f));
    layout.add(floatParam("emphasis", "Emphasis", 0.0f, 1.0f, 0.25f));
    // Service manual 5.17: contour no maximo leva o filtro de 440 Hz a
    // ~35 kHz = ~6,3 oitavas (a spec resumida diz 0-4; vale a calibracao).
    layout.add(floatParam("contour", "Amount of Contour (oct)", 0.0f, 6.3f, 3.0f));
    // Tempos = constante de tempo RC do circuito (attack mira 1,86x o pico).
    layout.add(floatParam("fAttack", "Filter Attack (s)", 0.001f, 10.0f, 0.003f, 0.2f));
    layout.add(floatParam("fDecay", "Filter Decay (s)", 0.004f, 35.0f, 0.12f, 0.2f));
    layout.add(floatParam("fSustain", "Filter Sustain", 0.0f, 1.0f, 0.25f));
    layout.add(boolParam("filterModOn", "Filter Modulation", false));
    layout.add(boolParam("keyControl1", "Keyboard Control 1", true));
    layout.add(boolParam("keyControl2", "Keyboard Control 2", false));

    // Modifiers - loudness contour
    layout.add(floatParam("aAttack", "Loudness Attack (s)", 0.001f, 10.0f, 0.003f, 0.2f));
    layout.add(floatParam("aDecay", "Loudness Decay (s)", 0.004f, 35.0f, 0.10f, 0.2f));
    layout.add(floatParam("aSustain", "Loudness Sustain", 0.0f, 1.0f, 0.85f));
    layout.add(boolParam("decayOn", "Decay On (release = decay)", true));

    // Output / extras
    layout.add(floatParam("volume", "Volume", 0.0f, 1.0f, 0.8f));
    // REVERB de mola (ciclo 5, decisao do Gabriel): o knob que era o
    // VOLUME do PHONES decorativo ("volumePhones", removido do layout
    // e da automacao) vira o retorno do tanque de molas. ID novo de
    // proposito: estado/automacao antigos de volumePhones NAO mapeiam
    // para ele (no desconhecido e removido em setStateInformation e
    // reverbMix ausente carrega no default 0 = bypass exato; presets
    // antigos sem reverbMix sao forcados a 0 em Presets.h). Fica no
    // lugar do antigo na lista, mas com versionHint 2 (parametro novo:
    // nao desloca os IDs de indice dos existentes no AU). Faixa 0..1
    // linear no parametro; a curva do knob (mix^1,5) vive no motor.
    // Nome exibido p/ host/editor: "Reverb" (serigrafia: REVERB).
    layout.add(floatParam("reverbMix", "Reverb", 0.0f, 1.0f, 0.0f, 1.0f, 2));
    layout.add(boolParam("mainOn", "Main Output On", true));
    layout.add(boolParam("a440", "A-440 Reference", false));
    layout.add(floatParam("drift", "Analog Drift (cents)", 0.0f, 12.0f, 2.5f));
    layout.add(floatParam("velocity", "Velocity Amount", 0.0f, 1.0f, 0.0f));
    layout.add(boolParam("legato", "Legato", true));
    layout.add(choiceParam("mode", "Mode", {"Mono", "Poly", "Unison"}, 0));
    layout.add(floatParam("unisonDetune", "Unison Detune (cents)", 0.0f, 50.0f, 14.0f));
    // Nasce ligado com volume 0: som inicial identico, mas o knob
    // EXTERNAL INPUT VOLUME funciona de cara (feedback classico).
    layout.add(boolParam("extOn", "External Input On", true));
    layout.add(boolParam("power", "Power", true));

    // Settings (v0.7.4), anexados no FIM do layout com versionHint 2
    // p/ nao deslocar indices de automacao existentes. Defaults =
    // comportamento da v0.7.3 (pitch +-7, A440, High 4x, ganho 0 dB,
    // velocity como estava: amount 0). Nao entram nos presets.
    layout.add(floatParam("pitchBendRange", "Pitch Bend Range (st)", 0.0f, 24.0f, 7.0f, 1.0f, 2));
    layout.add(boolParam("velocityOn", "Velocity On", true, 2));
    layout.add(choiceParam("velocityCurve", "Velocity Curve",
                           {"Linear", "Soft", "Hard"}, 0, 2));
    layout.add(floatParam("masterTune", "Master Tune A4 (Hz)", 415.3f, 466.2f, 440.0f, 1.0f, 2));
    layout.add(choiceParam("quality", "Quality", {"High (4x)", "Eco (2x)"}, 0, 2));
    layout.add(floatParam("outputGain", "Output Gain (dB)", -24.0f, 12.0f, 0.0f, 1.0f, 2));
    return layout;
}

MrMProcessor::MrMProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("External Input", AudioChannelSet::stereo(), true)
                         .withOutput("Output", AudioChannelSet::stereo(), true)),
      // ID de estado mantido como "MiniMoogState" (nome interno antigo)
      // para nao quebrar presets/estado salvos antes da renomeacao p/ Mr. M.
      apvts(*this, nullptr, "MiniMoogState", createLayout()),
      uiPitchBend(wheels.pitchBend),
      uiModWheel(wheels.modWheel) {
    for (auto& cc : ccByParam) cc.store(-1);
    for (auto* param : getParameters())
        if (auto* ranged = dynamic_cast<RangedAudioParameter*>(param))
            midiParamIds.push_back(ranged->paramID);
}

float MrMProcessor::getFloat(const char* id) const {
    return apvts.getRawParameterValue(id)->load();
}
bool MrMProcessor::getBool(const char* id) const { return getFloat(id) > 0.5f; }
int MrMProcessor::getChoice(const char* id) const { return (int)std::lround(getFloat(id)); }

mrm::Params MrMProcessor::readParams() {
    mrm::Params p;
    // LO = -48 st (4 oitavas abaixo do 8'); ver docs/referencias-sonoras.md.
    static const double rangeSemis[] = {-48.0, -24.0, -12.0, 0.0, 12.0, 24.0};
    for (int i = 0; i < 3; ++i) {
        auto n = String(i + 1);
        p.wave[i] = getChoice(("wave" + n).toRawUTF8());
        p.rangeSemis[i] = rangeSemis[jlimit(0, 5, getChoice(("range" + n).toRawUTF8()))];
        p.oscLevel[i] = getBool(("on" + n).toRawUTF8()) ? getFloat(("level" + n).toRawUTF8()) : 0.0;
    }
    p.detuneCents = {{0.0, getFloat("detune2"), getFloat("detune3")}};
    p.noiseLevel = getBool("noiseOn") ? getFloat("noiseLevel") : 0.0;
    p.noisePink = getBool("noisePink");
    p.extOn = getBool("extOn");
    p.extLevel = jlimit(0.0, 1.0, getFloat("drive") / 10.0);

    p.cutoffHz = getFloat("cutoff");
    p.resonance = getFloat("emphasis");
    p.contourOctaves = getFloat("contour");
    p.keyTrack = (getBool("keyControl1") ? 1.0 / 3.0 : 0.0)
               + (getBool("keyControl2") ? 2.0 / 3.0 : 0.0);

    // DECAY switch: on = os dois contours soltam na taxa do decay de cada
    // um; off = release curtissimo (~15 ms) nos dois.
    bool decayOn = getBool("decayOn");
    p.filterEnv = {getFloat("fAttack"), getFloat("fDecay"), getFloat("fSustain"),
                   decayOn ? getFloat("fDecay") : 0.015};
    p.ampEnv = {getFloat("aAttack"), getFloat("aDecay"), getFloat("aSustain"),
                decayOn ? getFloat("aDecay") : 0.015};

    p.glideSeconds = getBool("glideOn") ? getFloat("glide") : 0.0;
    p.legato = getBool("legato");
    p.tuneCents = getFloat("tune");
    p.driftCents = getFloat("drift");
    p.modMix = getFloat("modMix");
    p.oscModOn = getBool("oscModOn");
    p.filterModOn = getBool("filterModOn");
    p.osc3Keyboard = getBool("osc3Control");
    p.velocityAmount = getFloat("velocity");
    // Saida crua: quem combina POWER/MAIN OUTPUT/VOLUME principal (e
    // aplica o mesmo ganho ao A-440) e o motor, via outputGain().
    // reverbMix e o retorno do tanque de molas (0 = bypass exato).
    // volumePhones nao existe mais como parametro: o campo legado do
    // motor fica zerado e ignorado (estado antigo nao vira reverb).
    p.volume = getFloat("volume");
    p.reverbMix = getFloat("reverbMix");
    p.volumePhones = 0.0;
    p.mainOn = getBool("mainOn");
    p.powerOn = getBool("power");
    p.a440On = getBool("a440");
    p.mode = getChoice("mode");
    p.unisonDetuneCents = getFloat("unisonDetune");
    p.velocityEnabled = getBool("velocityOn");
    p.velocityCurve = getChoice("velocityCurve");
    p.masterTuneCents = 1200.0 * std::log2(jmax(1.0f, getFloat("masterTune")) / 440.0);
    p.ecoMode = getChoice("quality") == 1;
    p.outputGainDb = getFloat("outputGain");
    return p;
}

void MrMProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;
    engine.setParams(readParams());  // Eco do estado ja no prepare
    engine.prepare(sampleRate);
    monoBuffer.assign((size_t)jmax(1, samplesPerBlock), 0.0f);
    extBuffer.assign((size_t)jmax(1, samplesPerBlock), 0.0f);
}

bool MrMProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    auto out = layouts.getMainOutputChannelSet();
    auto in = layouts.getMainInputChannelSet();
    // Entrada externa mono/estereo, ou desativada (standalone sem entrada
    // habilitada e hosts que nao roteiam audio p/ instrumento nao quebram:
    // sem sinal externo, vale o feedback normalizado).
    bool inOk = in.isDisabled() || in == AudioChannelSet::mono()
             || in == AudioChannelSet::stereo();
    return inOk && (out == AudioChannelSet::mono() || out == AudioChannelSet::stereo());
}

void MrMProcessor::processBlock(AudioBuffer<float>& buffer, MidiBuffer& midi) {
    ScopedNoDenormals noDenormals;
    keyboardState.processNextMidiBuffer(midi, 0, buffer.getNumSamples(), true);
    engine.setParams(readParams());
    // Rodas: estado unico last-writer-wins (interface e MIDI escrevem no
    // mesmo atomic). Aqui so lemos e aplicamos ao motor; como nao ha um
    // segundo estado "da interface", nada sobrescreve o controlador.
    auto applyWheels = [this] {
        engine.setPitchBend(wheels.pitchBend.load() * getFloat("pitchBendRange"));
        engine.setModWheel(wheels.modWheel.load());
    };
    applyWheels();

    const int numSamples = buffer.getNumSamples();
    if ((int)monoBuffer.size() < numSamples) monoBuffer.assign((size_t)numSamples, 0.0f);
    if ((int)extBuffer.size() < numSamples) extBuffer.assign((size_t)numSamples, 0.0f);

    // Captura a entrada externa ANTES de escrever a saida (mesmo buffer):
    // estereo vira mono pela media, como o jack mono do original.
    std::fill(extBuffer.begin(), extBuffer.begin() + numSamples, 0.0f);
    if (auto* inBusPtr = getBus(true, 0); inBusPtr != nullptr && inBusPtr->isEnabled()) {
        auto inBus = getBusBuffer(buffer, true, 0);
        int inCh = inBus.getNumChannels();
        for (int ch = 0; ch < inCh; ++ch) {
            const float* src = inBus.getReadPointer(ch);
            for (int i = 0; i < numSamples; ++i)
                extBuffer[(size_t)i] += src[i] / (float)inCh;
        }
    }

    int pos = 0;
    auto renderUntil = [&](int end) {
        if (end > pos) {
            engine.process(monoBuffer.data() + pos, extBuffer.data() + pos, end - pos);
            pos = end;
        }
    };

    for (const auto meta : midi) {
        renderUntil(jlimit(0, numSamples, meta.samplePosition));
        const auto msg = meta.getMessage();
        if (msg.isNoteOn())
            engine.noteOn(msg.getNoteNumber(), msg.getFloatVelocity());
        else if (msg.isNoteOff())
            engine.noteOff(msg.getNoteNumber());
        else if (msg.isPitchWheel()) {
            wheels.setPitchFromMidi(msg.getPitchWheelValue());
            applyWheels();  // vale ja neste bloco, na posicao do evento
        } else if (msg.isController()) {
            const int cc = msg.getControllerNumber();
            const int value = msg.getControllerValue();
            int learnIdx = isReservedCc(cc) ? -1 : midiLearnIndex.exchange(-1);
            if (learnIdx >= 0) {
                for (int i = 0; i < kMaxMidiParams; ++i)
                    if (ccByParam[i].load() == cc) ccByParam[i].store(-1);
                if (learnIdx < kMaxMidiParams) ccByParam[learnIdx].store(cc);
                midiMapDirty.store(true);
            } else if (applyMidiCc(cc, value)) {
                // CC aprendido manda (inclusive CC1 sobre a mod wheel)
            } else if (cc == 1) {           // mod wheel do controlador
                wheels.setModFromMidi(value);
                applyWheels();
            } else if (cc == 64) {   // pedal de sustain
                engine.setSustainPedal(value >= 64);
            } else if (cc == 120) {  // all sound off: corte imediato
                engine.allSoundOff();
            } else if (cc == 121) {  // reset all controllers
                wheels.reset();
                engine.resetControllers();  // bend/mod zero + pedal solto
                applyWheels();
            } else if (cc == 123) {  // all notes off (release normal)
                engine.allNotesOff();
            }
        }
    }
    renderUntil(numSamples);
    // O A-440 nao e mais somado aqui: ele vive no motor, no caminho de
    // saida principal (sujeito a POWER, MAIN OUTPUT e VOLUME principal;
    // nao ao VOLUME do PHONES, como no original).

    // OVERLOAD: envelope do drive do caminho externo (depois do volume do
    // external input, antes do switch), normalizado p/ 1,0 = limiar da
    // lampada; o editor le overloadLevel > 1,0. Nao e nivel de saida.
    overloadLevel.store((float)engine.overloadLevel());

    auto outBus = getBusBuffer(buffer, false, 0);
    for (int ch = 0; ch < outBus.getNumChannels(); ++ch)
        outBus.copyFrom(ch, 0, monoBuffer.data(), numSamples);
}

AudioProcessorEditor* MrMProcessor::createEditor() {
    return new MrMEditor(*this);
}

void MrMProcessor::getStateInformation(MemoryBlock& destData) {
    flushMidiMapToState();
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary(*xml, destData);
}

void MrMProcessor::setStateInformation(const void* data, int sizeInBytes) {
    // Estado antigo pode trazer "skin"/"lfoRate" (removidos no ciclo 2)
    // e "volumePhones" (removido no ciclo 5, virou o knob REVERB): o
    // APVTS ignora IDs desconhecidos (setNewState so aplica parametros
    // do layout atual), e aqui os nos inertes sao removidos p/ nao
    // persistirem nem no estado salvo. Em particular, volumePhones
    // alto NAO vira reverb: "reverbMix" ausente carrega no default 0
    // (bypass exato). O restante carrega normalmente.
    if (auto xml = getXmlFromBinary(data, sizeInBytes)) {
        if (xml->hasTagName(apvts.state.getType())) {
            for (int i = xml->getNumChildElements() - 1; i >= 0; --i) {
                auto* child = xml->getChildElement(i);
                if (child->hasTagName("PARAM")
                    && apvts.getParameter(child->getStringAttribute("id")) == nullptr)
                    xml->removeChildElement(child, true);
            }
            apvts.replaceState(ValueTree::fromXml(*xml));
            // Mapa MIDI Learn salvo como "id=cc;id=cc" (v0.7.4+).
            for (auto& c : ccByParam) c.store(-1);
            auto mapText = apvts.state.getProperty("midiCcMap", "").toString();
            for (auto& pair : StringArray::fromTokens(mapText, ";", "")) {
                auto id = pair.upToFirstOccurrenceOf("=", false, false);
                int cc = pair.fromFirstOccurrenceOf("=", false, false).getIntValue();
                int idx = paramIndexForId(id);
                if (idx >= 0 && idx < kMaxMidiParams && cc >= 0 && cc <= 127
                    && !isReservedCc(cc))
                    ccByParam[idx].store(cc);
            }
        }
    }
}


// ---------------------------------------------------------- MIDI Learn
int MrMProcessor::paramIndexForId(const String& id) const {
    for (int i = 0; i < (int)midiParamIds.size(); ++i)
        if (midiParamIds[(size_t)i] == id) return i;
    return -1;
}
void MrMProcessor::beginMidiLearn(const String& paramId) {
    midiLearnIndex.store(paramIndexForId(paramId));
}
void MrMProcessor::cancelMidiLearn() { midiLearnIndex.store(-1); }
String MrMProcessor::midiLearnTargetId() const {
    int idx = midiLearnIndex.load();
    return (idx >= 0 && idx < (int)midiParamIds.size())
               ? midiParamIds[(size_t)idx] : String();
}
int MrMProcessor::ccForParam(const String& paramId) const {
    int idx = paramIndexForId(paramId);
    return (idx >= 0 && idx < kMaxMidiParams) ? ccByParam[idx].load() : -1;
}
void MrMProcessor::setCcForParam(const String& paramId, int cc) {
    int idx = paramIndexForId(paramId);
    if (idx < 0 || idx >= kMaxMidiParams) return;
    if (cc >= 0) {
        if (cc > 127 || isReservedCc(cc)) return;
        for (int i = 0; i < kMaxMidiParams; ++i)
            if (ccByParam[i].load() == cc) ccByParam[i].store(-1);
    }
    ccByParam[idx].store(cc);
    midiMapDirty.store(true);
    flushMidiMapToState();
}
void MrMProcessor::flushMidiMapToState() {
    if (!midiMapDirty.exchange(false)) return;
    StringArray pairs;
    for (int i = 0; i < (int)midiParamIds.size() && i < kMaxMidiParams; ++i) {
        int cc = ccByParam[i].load();
        if (cc >= 0) pairs.add(midiParamIds[(size_t)i] + "=" + String(cc));
    }
    apvts.state.setProperty("midiCcMap", pairs.joinIntoString(";"), nullptr);
}
bool MrMProcessor::applyMidiCc(int cc, int value) {
    for (int i = 0; i < (int)midiParamIds.size() && i < kMaxMidiParams; ++i) {
        if (ccByParam[i].load() != cc) continue;
        if (auto* param = apvts.getParameter(midiParamIds[(size_t)i])) {
            param->beginChangeGesture();
            param->setValueNotifyingHost(jlimit(0.0f, 1.0f, value / 127.0f));
            param->endChangeGesture();
        }
        return true;
    }
    return false;
}

AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new MrMProcessor(); }

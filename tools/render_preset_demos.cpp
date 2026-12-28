// Demos WAV de uma selecao dos presets de fabrica v2 (motor DSP, sem JUCE).
// Uso: render_preset_demos <pasta-de-saida>
#include "Engine.h"
#include "FactoryPresets.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>
using namespace mrm;
namespace {
constexpr int kSr = 48000;
bool writeWav(const std::string& path, const std::vector<float>& s) {
    FILE* f = std::fopen(path.c_str(), "wb"); if (!f) return false;
    auto p32 = [&](uint32_t v){ std::fwrite(&v,4,1,f); };
    auto p16 = [&](uint16_t v){ std::fwrite(&v,2,1,f); };
    uint32_t bytes = (uint32_t)s.size()*4;
    std::fwrite("RIFF",1,4,f); p32(36+bytes); std::fwrite("WAVEfmt ",1,8,f);
    p32(16); p16(1); p16(2); p32(kSr); p32(kSr*4); p16(4); p16(16);
    std::fwrite("data",1,4,f); p32(bytes);
    for (float x : s) { int16_t v=(int16_t)std::lround(clampd(x,-1,1)*32767); p16((uint16_t)v); p16((uint16_t)v); }
    std::fclose(f); return true;
}
Params toParams(const factory::FactoryPreset& f) {
    std::map<std::string,double> m;
    for (int i=0;i<48;++i) m[f.paramIds[i]]=f.paramValues[i];
    auto g=[&](const char* id){ return m[id]; };
    Params p; static const double semis[]={-48,-24,-12,0,12,24};
    for (int i=0;i<3;++i){ auto n=std::to_string(i+1);
        p.wave[i]=(int)g(("wave"+n).c_str());
        p.rangeSemis[i]=semis[(int)g(("range"+n).c_str())];
        p.oscLevel[i]=g(("on"+n).c_str())>0.5?g(("level"+n).c_str()):0.0; }
    p.detuneCents={{0,g("detune2"),g("detune3")}};
    p.noiseLevel=g("noiseOn")>0.5?g("noiseLevel"):0; p.noisePink=g("noisePink")>0.5;
    p.extOn=g("extOn")>0.5; p.extLevel=g("drive")/10.0;
    p.cutoffHz=g("cutoff"); p.resonance=g("emphasis"); p.contourOctaves=g("contour");
    p.keyTrack=(g("keyControl1")>0.5?1.0/3:0)+(g("keyControl2")>0.5?2.0/3:0);
    bool d=g("decayOn")>0.5;
    p.filterEnv={g("fAttack"),g("fDecay"),g("fSustain"),d?g("fDecay"):0.015};
    p.ampEnv={g("aAttack"),g("aDecay"),g("aSustain"),d?g("aDecay"):0.015};
    p.glideSeconds=g("glideOn")>0.5?g("glide"):0; p.legato=g("legato")>0.5;
    p.tuneCents=g("tune"); p.driftCents=g("drift"); p.modMix=g("modMix");
    p.oscModOn=g("oscModOn")>0.5; p.filterModOn=g("filterModOn")>0.5;
    p.osc3Keyboard=g("osc3Control")>0.5; p.velocityAmount=g("velocity");
    p.volume=g("volume"); p.reverbMix=g("reverbMix"); p.volumePhones=0;
    p.mainOn=g("mainOn")>0.5; p.powerOn=g("power")>0.5; p.a440On=g("a440")>0.5;
    p.mode=(int)g("mode"); p.unisonDetuneCents=g("unisonDetune");
    return p;
}
struct Ev{ double t; int note; bool on; };
std::vector<float> render(const Params& p,double secs,std::vector<Ev> ev,double& peak){
    Engine e; e.prepare(kSr); e.setParams(p);
    std::vector<float> out((size_t)(secs*kSr)); size_t n=0;
    for(size_t i=0;i<out.size();++i){ double t=(double)i/kSr;
        while(n<ev.size()&&ev[n].t<=t){ ev[n].on?e.noteOn(ev[n].note,0.92):e.noteOff(ev[n].note); ++n; }
        e.setParams(p); out[i]=(float)e.processSample(); }
    peak=0; for(float x:out) peak=std::max(peak,(double)std::abs(x));
    if(peak>0){ double gain=0.891/peak; for(auto&x:out)x=(float)(x*gain); }
    return out;
}
std::vector<Ev> phrase(const std::string& cat){
    std::vector<Ev> ev;
    if(cat=="Bass"){ int r[]={36,36,39,36,41,36,34,39,36,36,43,41,39,36,34,31};
        for(int i=0;i<16;++i){ev.push_back({i*.26,r[i],true});ev.push_back({i*.26+.22,r[i],false});} }
    else if(cat=="Lead"){ int r[]={69,72,76,79,76,74,72,69};
        for(int i=0;i<8;++i){ev.push_back({.1+i*.55,r[i],true}); if(i)ev.push_back({.12+i*.55,r[i-1],false});}
        ev.push_back({4.8,r[7],false}); }
    else if(cat=="Keys/Pads"){ int c1[]={57,60,64,67},c2[]={55,59,62,65};
        for(int n:c1)ev.push_back({.1,n,true}); for(int n:c1)ev.push_back({2.6,n,false});
        for(int n:c2)ev.push_back({2.7,n,true}); for(int n:c2)ev.push_back({5.2,n,false}); }
    else if(cat=="Arp/Pluck"){ int r[]={57,60,64,69,64,60,57,60,62,65,69,65,62,60,57,55};
        for(int i=0;i<16;++i){ev.push_back({i*.24,r[i],true});ev.push_back({i*.24+.2,r[i],false});} }
    else if(cat=="Percussion"){ int r[]={36,36,38,36,36,42,38,36};
        for(int i=0;i<8;++i){ev.push_back({i*.4,r[i],true});ev.push_back({i*.4+.3,r[i],false});} }
    else { ev.push_back({.1,45,true}); ev.push_back({4.6,45,false}); }
    return ev;
}
} // namespace
int main(int argc,char**argv){
    std::string dir=argc>1?argv[1]:".";
    const char* wanted[]={"Moroder Pulse Bass","Feedback Fat Bass","Electric Friend Lead",
      "Unison Arena Lead","Vox Humana Pad","Blade Pad","Electric Piano Keys","Oxygene Arp",
      "Rubber Pluck","Analog Kick","Noise Snare","Ocean Waves FX","Spring Splash FX"};
    int idx=1;
    for(const char* name:wanted) for(const auto& f:factory::kPresets)
        if(std::strcmp(f.name,name)==0){
            double peak; auto audio=render(toParams(f),5.6,phrase(f.category),peak);
            char file[256]; std::snprintf(file,sizeof file,"%s/presets-v2-%02d-%s.wav",dir.c_str(),idx++,name);
            for(char* c=file;*c;++c) if(*c==' ')*c='-';
            std::printf("%s (%s) pico %.3f -> %s\n",name,f.category,peak,writeWav(file,audio)?"ok":"FALHOU");
        }
    return 0;
}

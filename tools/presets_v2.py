#!/usr/bin/env python3
"""Acrescenta os 100 presets v2 ao banco (idempotente) e migra volumePhones->reverbMix=0 nos antigos.
Uso: python3 tools/presets_v2.py && python3 tools/generate_factory_presets.py
"""
import json, pathlib, collections
ROOT=pathlib.Path('/home/hatch/workspace/minimoog-vst3')
path=ROOT/'docs/presets-fabrica.json'
data=json.loads(path.read_text())
BASE=dict(tune=0,glide=0.05,glideOn=False,modMix=0,oscModOn=False,osc3Control=True,
 wave1=2,range1=2,wave2=2,range2=2,detune2=6,wave3=2,range3=3,detune3=0,
 level1=0.8,on1=True,level2=0.7,on2=True,level3=0,on3=False,drive=0,extOn=True,
 noiseLevel=0,noiseOn=False,noisePink=False,cutoff=600,emphasis=0.3,contour=3.0,
 fAttack=0.003,fDecay=0.2,fSustain=0.25,filterModOn=False,keyControl1=True,keyControl2=False,
 aAttack=0.003,aDecay=0.15,aSustain=0.85,decayOn=True,volume=0.75,reverbMix=0,
 mainOn=True,a440=False,power=True,drift=2.5,velocity=0,legato=True,mode=0,unisonDetune=14)
# aliases curtos
AL=dict(w1='wave1',r1='range1',w2='wave2',r2='range2',d2='detune2',w3='wave3',r3='range3',d3='detune3',
 l1='level1',l2='level2',l3='level3',cut='cutoff',emp='emphasis',con='contour',fa='fAttack',fd='fDecay',fs='fSustain',
 aa='aAttack',ad='aDecay',as_='aSustain',vol='volume',rev='reverbMix',kc2='keyControl2',kc1='keyControl1',
 gl='glide',glOn='glideOn',osc3ctl='osc3Control',oscMod='oscModOn',filtMod='filterModOn',uni='unisonDetune',vel='velocity')
def P(**kw):
    p=dict(BASE)
    for k,v in kw.items(): p[AL.get(k,k)]=v
    # osc ligado se nivel>0 salvo override explicito
    for i in (1,2,3):
        if f'on{i}' not in kw: p[f'on{i}']=p[f'level{i}']>0
    return p
E=[]  # name, category, reference, authenticity, description, params
def add(name,cat,ref,auth,desc,**kw): E.append(dict(name=name,category=cat,reference=ref,authenticity=auth,description=desc,params=P(**kw)))

# ---------------- BASS (+15) ----------------
add('Moroder Pulse Bass','Bass',"Donna Summer — 'I Feel Love' (1977), Giorgio Moroder",'aproximacao','Pulso sequenciado e hipnótico; o original é modular com delay — toque em colcheias e some eco externo.',w1=4,r1=2,w2=2,r2=2,d2=3,l1=.85,l2=.5,cut=520,emp=.45,con=3.2,fd=.14,fs=.18,ad=.12,as_=.7)
add('Numan Chug Bass','Bass',"Gary Numan — 'Cars' (1979)",'original','Riff grave e encorpado de synth-pop, serras em uníssono com mordida curta.',w1=2,r1=2,w2=2,r2=2,d2=8,l1=.85,l2=.8,cut=700,emp=.35,con=2.6,fd=.16,fs=.3,ad=.14,as_=.8)
add('Stir It Up Bass','Bass',"Bob Marley & The Wailers — 'Stir It Up' (1973), Tyrone Downie",'original','Baixo redondo e preguiçoso de reggae, quadrada grave com pouco brilho.',w1=3,r1=1,w2=0,r2=2,l1=.9,l2=.45,cut=320,emp=.2,con=2.2,fd=.25,fs=.3,aa=.006,ad=.2,as_=.85,gl=.04,glOn=True)
add('City Groove Bass','Bass',"Stevie Wonder — 'Living for the City' (1973)",'original','Funk urbano articulado, contour elástico e ataque percussivo.',w1=2,r1=2,w2=3,r2=2,d2=-5,l1=.8,l2=.65,cut=380,emp=.4,con=4.0,fd=.16,fs=.15,ad=.14,as_=.75,vel=.4)
add('Oxygene Deep Bass','Bass',"Jean-Michel Jarre — 'Oxygène' (1976)",'original-estilo','Baixo espacial e sustentado, glide lento entre notas longas.',w1=2,r1=1,w2=2,r2=2,d2=5,l1=.85,l2=.55,cut=450,emp=.3,con=2.4,fd=.6,fs=.4,aa=.01,ad=.5,as_=.9,gl=.22,glOn=True,rev=.18)
add('Phaedra Sequence Bass','Bass',"Tangerine Dream — 'Phaedra' (1974)",'original-estilo','Baixo de sequenciador Berlin School, pulso estreito e ressonância cantando.',w1=5,r1=2,w2=2,r2=2,d2=4,l1=.8,l2=.5,cut=600,emp=.62,con=3.4,fd=.12,fs=.2,ad=.1,as_=.65)
add('Computer Love Bass','Bass',"Kraftwerk — 'Computer Love' (1981)",'original-estilo','Baixo melódico e limpo de synth-pop alemão, quase cantado.',w1=3,r1=2,w2=2,r2=3,l1=.8,l2=.4,cut=800,emp=.22,con=2.0,fd=.3,fs=.45,aa=.008,ad=.25,as_=.85,gl=.06,glOn=True)
add('Man Machine Bass','Bass',"Kraftwerk — 'The Man-Machine' (1978)",'original-estilo','Motor robótico grave, pouca ressonância e envelope seco.',w1=4,r1=1,w2=4,r2=2,l1=.85,l2=.6,cut=480,emp=.18,con=2.4,fd=.1,fs=.25,ad=.09,as_=.7,drift=.5)
add('Dub Sub Bass','Bass','Receita dub/reggae clássica','generico','Sub senoidal com peso e cauda de mola discreta; segure notas longas.',w1=0,r1=1,w2=3,r2=1,l1=.7,l2=.55,cut=240,emp=.55,con=1.6,fd=.4,fs=.35,aa=.01,ad=.4,as_=.9,rev=.22,vol=.8)
add('Acid Ladder Bass','Bass','Acid house anos 80 (aproximação de gesto)','aproximacao','Ressonância alta e contour nervoso para linhas acid; mexa no cutoff ao vivo.',w1=2,r1=2,w2=2,r2=2,d2=2,l1=.85,l2=.35,cut=350,emp=.78,con=4.6,fd=.14,fs=.08,ad=.12,as_=.6,gl=.08,glOn=True)
add('Berlin School Bass','Bass','Escola de Berlim — sequenciadores anos 70','generico','Três osciladores em oitavas para sequências hipnóticas.',w1=2,r1=1,w2=2,r2=2,d2=6,w3=3,r3=3,l1=.75,l2=.65,l3=.35,cut=550,emp=.5,con=3.0,fd=.18,fs=.25,ad=.15,as_=.75)
add('Fretless Synth Bass','Bass','Receita clássica de baixo sem trastes','generico','Ataque macio e glide expressivo, como baixo fretless eletrônico.',w1=0,r1=2,w2=2,r2=2,d2=3,l1=.75,l2=.5,cut=420,emp=.28,con=2.8,fa=.03,fd=.35,fs=.3,aa=.025,ad=.3,as_=.85,gl=.14,glOn=True,vel=.5)
add('Thumb Funk Bass','Bass','Funk anos 70 — receita de slap sintetizado','generico','Estalo curto de filtro e corpo quadrado para grooves sincopados.',w1=3,r1=2,w2=2,r2=3,l1=.85,l2=.45,cut=300,emp=.5,con=4.4,fd=.09,fs=.1,ad=.09,as_=.65,vel=.6)
add('Feedback Fat Bass','Bass','Truque clássico saída→entrada (manual do Mr. M)','generico','Feedback externo engrossando o baixo com saturação de médios.',w1=2,r1=2,w2=3,r2=1,l1=.75,l2=.6,drive=4.5,cut=500,emp=.35,con=3.0,fd=.2,fs=.3,ad=.18,as_=.8,vol=.62)
add('Spring Room Bass','Bass','Baixo de estúdio anos 70 com reverb de mola','generico','Baixo redondo numa sala de mola, clima de amp valvulado.',w1=2,r1=2,w2=0,r2=2,d2=4,l1=.8,l2=.5,cut=460,emp=.3,con=2.8,fd=.22,fs=.3,ad=.2,as_=.85,rev=.3,vol=.7)

# ---------------- LEAD (+20) ----------------
add('Electric Friend Lead','Lead',"Gary Numan — 'Are Friends Electric?' (1979)",'original','Lead gordo e melancólico de synth-pop, serras desafinadas e glide curto.',w1=2,r1=3,w2=2,r2=3,d2=9,l1=.8,l2=.75,cut=1500,emp=.3,con=2.0,fd=.35,fs=.55,aa=.01,ad=.3,as_=.9,gl=.07,glOn=True)
add('Oxygene Lead','Lead',"Jean-Michel Jarre — 'Oxygène Part IV' (1976)",'original-estilo','Melodia espacial e assobiada; suba a MOD. para vibrato.',w1=3,r1=3,w2=0,r2=4,l1=.75,l2=.4,w3=0,r3=0,d3=150,l3=0,osc3ctl=False,oscMod=True,cut=2200,emp=.25,con=1.6,fd=.4,fs=.6,aa=.015,ad=.35,as_=.9,gl=.1,glOn=True,rev=.25)
add('Lamb Lead','Lead',"Genesis — 'The Lamb Lies Down on Broadway' (1974), Tony Banks",'original-estilo','Lead prog expressivo e vocal, ressonância na beira do canto.',w1=2,r1=3,w2=2,r2=3,d2=7,l1=.8,l2=.7,cut=1300,emp=.55,con=2.4,fd=.3,fs=.5,aa=.008,ad=.3,as_=.9,gl=.12,glOn=True)
add('Switched-On Lead','Lead',"Wendy Carlos — 'Switched-On Bach' (1968)",'original-familia','Timbre barroco articulado de modular, pulso estreito e envelope de cravo.',w1=5,r1=3,w2=5,r2=4,d2=2,l1=.8,l2=.45,cut=2600,emp=.2,con=1.8,fd=.18,fs=.35,aa=.004,ad=.16,as_=.7,drift=1)
add('Popcorn Lead','Lead',"Hot Butter — 'Popcorn' (1972)",'aproximacao','Lead saltitante e nasal de novelty pop eletrônico.',w1=4,r1=4,w2=3,r2=4,d2=4,l1=.8,l2=.5,cut=2400,emp=.45,con=2.2,fd=.12,fs=.3,ad=.1,as_=.65,gl=.03,glOn=True)
add('Doctor Theme Lead','Lead','Tema de ficção científica britânico anos 70','aproximacao','Lead assobiado e misterioso; suba a MOD. para o vibrato fantasma.',w1=0,r1=4,w2=3,r2=4,l1=.7,l2=.45,w3=0,r3=0,d3=140,l3=0,osc3ctl=False,oscMod=True,cut=2800,emp=.35,con=1.4,fd=.5,fs=.65,aa=.02,ad=.45,as_=.9,gl=.16,glOn=True,rev=.3)
add('Samba Synth Lead','Lead','Fusion brasileira anos 70 — gesto de lead cantado','generico','Lead quente e dançante com glide de fraseado.',w1=2,r1=3,w2=3,r2=3,d2=6,l1=.8,l2=.6,cut=1700,emp=.35,con=2.2,fd=.25,fs=.5,aa=.006,ad=.22,as_=.88,gl=.09,glOn=True,rev=.15)
add('Screaming Fifth Lead','Lead','Receita clássica: oscilador em quinta','generico','Oscilador 2 uma quinta acima para lead heroico de prog.',w1=2,r1=3,w2=2,r2=3,d2=700,l1=.8,l2=.55,cut=1600,emp=.4,con=2.4,fd=.3,fs=.5,aa=.008,ad=.28,as_=.9,gl=.08,glOn=True)
add('Octave Shout Lead','Lead','Receita clássica de lead em oitavas','generico','Dois osciladores em oitava, brilho cortante para refrões.',w1=2,r1=3,w2=2,r2=4,d2=3,l1=.8,l2=.6,cut=2100,emp=.3,con=2.0,fd=.25,fs=.55,aa=.005,ad=.22,as_=.88)
add('Whistle Pure Lead','Lead','Receita de flauta/assobio eletrônico','generico','Triangular quase senoidal com sopro de noise rosa.',w1=0,r1=4,w2=0,r2=4,d2=2,l1=.85,l2=.4,noiseLevel=.08,noiseOn=True,noisePink=True,cut=3200,emp=.18,con=1.2,fa=.04,fd=.4,fs=.6,aa=.035,ad=.4,as_=.9,rev=.28)
add('Growl Lead','Lead','Lead saturado por feedback — truque clássico','generico','Lead áspero com feedback externo e médios empurrados.',w1=2,r1=3,w2=2,r2=3,d2=8,l1=.75,l2=.7,drive=5.5,cut=1200,emp=.45,con=2.6,fd=.3,fs=.5,aa=.006,ad=.28,as_=.88,vol=.58,gl=.06,glOn=True)
add('Unison Arena Lead','Lead','Lead moderno de arena em Unison','generico','Quatro vozes desafinadas para solo enorme.',w1=2,r1=3,w2=2,r2=3,d2=5,l1=.8,l2=.75,cut=1800,emp=.32,con=2.2,fd=.3,fs=.55,aa=.008,ad=.3,as_=.9,mode=2,uni=22,rev=.2,vol=.62)
add('Soft Horn Lead','Lead','Trompa suave — receita de metais','generico','Ataque arredondado de trompa, sustain cantado.',w1=2,r1=3,w2=4,r2=3,d2=4,l1=.75,l2=.55,cut=900,emp=.28,con=2.6,fa=.09,fd=.5,fs=.55,aa=.07,ad=.45,as_=.9,rev=.18)
add('Reed Pipe Lead','Lead','Palheta/órgão de tubos — receita clássica','generico','Pulso estreito nasal, como palheta de órgão antigo.',w1=5,r1=3,w2=5,r2=4,d2=1,l1=.8,l2=.5,cut=1900,emp=.4,con=1.5,fa=.02,fd=.3,fs=.6,aa=.018,ad=.3,as_=.9)
add('Theremin Ghost Lead','Lead','Theremin — gesto clássico de ficção','aproximacao','Senoide fantasma com glide longo; suba a MOD. devagar.',w1=0,r1=4,w2=0,r2=5,l1=.85,l2=.25,w3=0,r3=0,d3=120,l3=0,osc3ctl=False,oscMod=True,cut=3000,emp=.15,con=.8,fa=.12,fd=.8,fs=.7,aa=.1,ad=.8,as_=.92,gl=.35,glOn=True,rev=.35)
add('Blues Harp Lead','Lead','Gaita amplificada — aproximação de gesto','aproximacao','Lead rasgado e expressivo com feedback e velocity.',w1=4,r1=3,w2=2,r2=3,d2=6,l1=.8,l2=.6,drive=3.5,cut=1400,emp=.5,con=2.8,fd=.22,fs=.45,aa=.006,ad=.2,as_=.85,vel=.65,vol=.65,gl=.05,glOn=True)
add('Crystal Bell Lead','Lead','Sino cristalino por auto-oscilação parcial','generico','Brilho de sino com filtro ressonante e cauda de mola.',w1=0,r1=4,w2=0,r2=5,d2=3,l1=.7,l2=.4,cut=2600,emp=.72,con=2.0,fd=.7,fs=.25,aa=.004,ad=.7,as_=.45,rev=.32,vol=.68)
add('Analog Scream Lead','Lead','Lead extremo de ressonância','generico','Filtro no limite do grito para solos agressivos.',w1=2,r1=3,w2=2,r2=4,d2=-6,l1=.8,l2=.55,cut=1100,emp=.82,con=3.2,fd=.35,fs=.4,aa=.005,ad=.3,as_=.85,gl=.07,glOn=True,vol=.66)
add('Velvet Lead','Lead','Lead aveludado de balada anos 70','generico','Quadradas macias e filtro fechado para melodia romântica.',w1=3,r1=3,w2=3,r2=3,d2=8,l1=.75,l2=.65,cut=950,emp=.22,con=1.8,fa=.03,fd=.45,fs=.6,aa=.025,ad=.4,as_=.9,gl=.11,glOn=True,rev=.24)
add('Saw Choir Lead','Lead','Coro de serras em Unison','generico','Massa coral de serras desafinadas, lenta e larga.',w1=2,r1=3,w2=2,r2=3,d2=11,l1=.75,l2=.75,cut=1500,emp=.25,con=1.6,fa=.06,fd=.7,fs=.65,aa=.05,ad=.65,as_=.92,mode=2,uni=30,rev=.3,vol=.58)

# ---------------- KEYS/PADS (+21) ----------------
add('Vox Humana Pad','Keys/Pads',"Gary Numan — 'Cars' (1979), clima Polymoog",'aproximacao','Pad vocal envidraçado em Poly; o original é outro instrumento, aqui o gesto.',w1=4,r1=3,w2=4,r2=3,d2=9,l1=.7,l2=.65,cut=1300,emp=.35,con=1.4,fa=.25,fd=1.2,fs=.6,aa=.22,ad=1.1,as_=.9,mode=1,rev=.28,vol=.62)
add('Blade Pad','Keys/Pads','Pad cinematográfico anos 80 (aproximação)','aproximacao','Massa lenta e brilhante para acordes de cinema.',w1=2,r1=3,w2=2,r2=3,d2=12,l1=.72,l2=.72,cut=1100,emp=.3,con=1.8,fa=.6,fd=2.0,fs=.65,aa=.55,ad=1.8,as_=.92,mode=1,rev=.38,vol=.58)
add('Airport Pad','Keys/Pads','Ambient anos 70 — acordes flutuantes','generico','Pad quase imóvel, ataque de nuvem e mola longa.',w1=0,r1=3,w2=2,r2=3,d2=7,l1=.65,l2=.55,cut=850,emp=.25,con=1.2,fa=.8,fd=2.5,fs=.7,aa=.75,ad=2.2,as_=.92,mode=1,rev=.45,vol=.6)
add('Electric Piano Keys','Keys/Pads','Piano elétrico — receita clássica','generico','Dente curto e corpo triangular para acordes funk/jazz.',w1=0,r1=3,w2=3,r2=4,l1=.8,l2=.35,cut=1800,emp=.3,con=2.6,fd=.35,fs=.2,aa=.004,ad=.35,as_=.45,mode=1,vel=.6,rev=.15)
add('Clavinet Keys','Keys/Pads','Clavinet funk — aproximação de gesto','aproximacao','Ataque seco e nasal para riffs percussivos de teclado.',w1=5,r1=3,w2=4,r2=3,d2=3,l1=.82,l2=.6,cut=2200,emp=.45,con=2.4,fd=.12,fs=.18,aa=.003,ad=.12,as_=.4,mode=1,vel=.55)
add('Harpsichord Keys','Keys/Pads','Cravo eletrônico — receita barroca','generico','Pulso brilhante e decay rápido para contraponto.',w1=5,r1=3,w2=5,r2=4,d2=2,l1=.8,l2=.5,cut=3000,emp=.25,con=1.6,fd=.25,fs=.12,aa=.003,ad=.25,as_=.25,mode=1,rev=.12)
add('Church Organ Keys','Keys/Pads','Órgão de igreja — registros combinados','generico','Três osciladores em oitavas como registros de órgão.',w1=3,r1=2,w2=3,r2=3,w3=3,r3=4,l1=.7,l2=.65,l3=.45,cut=1600,emp=.18,con=.8,fa=.04,fd=.5,fs=.75,aa=.035,ad=.5,as_=.92,mode=1,rev=.4,vol=.6)
add('Farfisa Keys','Keys/Pads','Órgão combo anos 60 — aproximação','aproximacao','Órgão barato e brilhante de banda de garagem.',w1=4,r1=3,w2=2,r2=4,d2=5,l1=.78,l2=.45,cut=2600,emp=.3,con=1.0,fa=.015,fd=.3,fs=.65,aa=.012,ad=.3,as_=.9,mode=1,rev=.18)
add('String Ensemble Pad','Keys/Pads','Máquina de cordas anos 70 — aproximação','aproximacao','Cordas desafinadas em Poly com ataque de arco.',w1=2,r1=3,w2=2,r2=3,d2=14,l1=.7,l2=.7,cut=1400,emp=.22,con=1.3,fa=.35,fd=1.4,fs=.65,aa=.3,ad=1.3,as_=.92,mode=1,rev=.3,vol=.6)
add('Brass Section Poly','Keys/Pads','Seção de metais — receita Sound On Sound','generico','Metais em acorde com swell de filtro.',w1=2,r1=3,w2=2,r2=3,d2=8,l1=.75,l2=.7,cut=750,emp=.32,con=2.8,fa=.1,fd=.7,fs=.55,aa=.08,ad=.65,as_=.9,mode=1,rev=.2,vol=.64)
add('Soft Brass Pad','Keys/Pads','Metais macios de balada','generico','Brass arredondado e lento para harmonias quentes.',w1=2,r1=3,w2=4,r2=3,d2=6,l1=.72,l2=.6,cut=650,emp=.25,con=2.2,fa=.3,fd=1.2,fs=.6,aa=.28,ad=1.1,as_=.92,mode=1,rev=.26,vol=.62)
add('Glass Keys','Keys/Pads','Teclas de vidro — receita cristalina','generico','Ataque de sino curto sobre corpo senoidal.',w1=0,r1=4,w2=0,r2=5,l1=.75,l2=.4,cut=3200,emp=.55,con=1.8,fd=.5,fs=.18,aa=.003,ad=.5,as_=.35,mode=1,rev=.3,vel=.5)
add('Toy Piano Keys','Keys/Pads','Piano de brinquedo eletrônico','generico','Tecla pequena e desafinada, charme lo-fi.',w1=0,r1=4,w2=3,r2=5,d2=9,l1=.78,l2=.3,cut=2400,emp=.35,con=1.6,fd=.3,fs=.1,aa=.003,ad=.3,as_=.2,mode=1,drift=6,rev=.14)
add('Vibraphone Keys','Keys/Pads','Vibrafone — receita de lâminas','generico','Lâmina metálica com tremolo via MOD. (suba a roda).',w1=0,r1=4,w2=0,r2=5,l1=.82,l2=.35,w3=0,r3=0,d3=165,l3=0,osc3ctl=False,oscMod=True,cut=3000,emp=.3,con=1.2,fd=1.0,fs=.15,aa=.004,ad=1.0,as_=.3,mode=1,rev=.22)
add('Marimba Keys','Keys/Pads','Marimba sintetizada — receita clássica','generico','Madeira percussiva e redonda para melodias curtas.',w1=0,r1=3,w2=0,r2=4,l1=.85,l2=.4,cut=1500,emp=.45,con=2.4,fd=.28,fs=.08,aa=.003,ad=.28,as_=.15,mode=1,vel=.6)
add('Kalimba Keys','Keys/Pads','Kalimba eletrônica','generico','Lâmina africana brilhante com cauda curta.',w1=0,r1=4,w2=3,r2=5,l1=.8,l2=.28,cut=2800,emp=.5,con=1.8,fd=.4,fs=.1,aa=.003,ad=.4,as_=.2,mode=1,rev=.18,vel=.5)
add('Warm Rhodes Pad','Keys/Pads','Piano elétrico quente com pad por baixo','aproximacao','Acordes macios e sustentados de soul/jazz.',w1=0,r1=3,w2=3,r2=3,d2=4,l1=.78,l2=.5,cut=1200,emp=.28,con=2.0,fa=.02,fd=.8,fs=.35,aa=.015,ad=.8,as_=.65,mode=1,rev=.24,vel=.55)
add('Choir Aah Pad','Keys/Pads','Coro sintetizado — formante simples','generico','Vogal aberta em Poly, filtro como formante.',w1=4,r1=3,w2=2,r2=3,d2=10,l1=.68,l2=.6,cut=950,emp=.58,con=1.1,fa=.4,fd=1.6,fs=.65,aa=.38,ad=1.5,as_=.92,mode=1,rev=.36,vol=.6)
add('Analog Rain Pad','Keys/Pads','Pad com noise rosa — chuva analógica','generico','Acorde macio sob chuva de noise rosa filtrado.',w1=2,r1=3,w2=0,r2=3,d2=8,l1=.62,l2=.55,noiseLevel=.16,noiseOn=True,noisePink=True,cut=900,emp=.3,con=1.2,fa=.5,fd=1.8,fs=.65,aa=.45,ad=1.7,as_=.92,mode=1,rev=.34,vol=.6)
add('Sunset Pad','Keys/Pads','Pad synthwave quente em Unison','generico','Pôr do sol analógico, serras largas e mola.',w1=2,r1=3,w2=2,r2=3,d2=13,l1=.72,l2=.72,cut=1050,emp=.28,con=1.5,fa=.45,fd=1.6,fs=.65,aa=.4,ad=1.5,as_=.92,mode=2,uni=26,rev=.34,vol=.56)
add('Cathedral Pad','Keys/Pads','Pad de catedral — oitavas e mola longa','generico','Oitavas graves e agudas numa nave de reverb de mola.',w1=2,r1=2,w2=2,r2=3,w3=0,r3=4,l1=.65,l2=.6,l3=.4,cut=1000,emp=.3,con=1.3,fa=.6,fd=2.2,fs=.7,aa=.55,ad=2.0,as_=.93,mode=1,rev=.5,vol=.56)

# ---------------- ARP/PLUCK (+15) ----------------
add('Oxygene Arp','Arp/Pluck',"Jean-Michel Jarre — sequências de 'Oxygène' (1976)",'original-estilo','Arpejo espacial brilhante; toque notas repetidas ou sequenciador.',w1=3,r1=3,w2=2,r2=4,l1=.78,l2=.45,cut=1900,emp=.4,con=2.6,fd=.16,fs=.2,ad=.14,as_=.55,rev=.2)
add('Berlin Arp','Arp/Pluck','Escola de Berlim — arpejos hipnóticos','generico','Pulso ressonante para sequências longas.',w1=5,r1=3,w2=2,r2=3,d2=5,l1=.8,l2=.5,cut=900,emp=.65,con=3.2,fd=.13,fs=.15,ad=.11,as_=.5)
add('Moroder Arp','Arp/Pluck','Disco eletrônica — arpejo de oitavas','aproximacao','Oitavas dançantes e secas para pista.',w1=4,r1=2,w2=4,r2=3,l1=.82,l2=.55,cut=1100,emp=.42,con=2.8,fd=.1,fs=.18,ad=.09,as_=.55)
add('Glass Arp','Arp/Pluck','Arpejo cristalino minimalista','generico','Notas de vidro repetidas com cauda de mola.',w1=0,r1=4,w2=0,r2=4,d2=4,l1=.8,l2=.45,cut=3000,emp=.5,con=1.8,fd=.3,fs=.12,ad=.3,as_=.3,rev=.3)
add('Rubber Pluck','Arp/Pluck','Pluck elástico de funk','generico','Borracha percussiva para riffs sincopados.',w1=3,r1=2,w2=2,r2=3,l1=.85,l2=.45,cut=420,emp=.55,con=4.2,fd=.1,fs=.08,ad=.1,as_=.45,vel=.55)
add('Harp Pluck','Arp/Pluck','Harpa sintetizada','generico','Dedilhado luminoso em Poly para arpejos de acorde.',w1=0,r1=3,w2=2,r2=4,l1=.78,l2=.4,cut=2200,emp=.35,con=2.0,fd=.5,fs=.15,ad=.5,as_=.35,mode=1,rev=.26,vel=.5)
add('Koto Pluck','Arp/Pluck','Koto eletrônico — aproximação','aproximacao','Corda pinçada oriental, ataque brilhante e curto.',w1=5,r1=3,w2=0,r2=4,l1=.8,l2=.45,cut=2600,emp=.48,con=2.2,fd=.32,fs=.1,ad=.32,as_=.25,rev=.16,vel=.55)
add('Banjo Pluck','Arp/Pluck','Banjo sintetizado','generico','Pinçada metálica e alegre para melodias rápidas.',w1=4,r1=3,w2=4,r2=4,d2=3,l1=.82,l2=.5,cut=2800,emp=.4,con=1.9,fd=.18,fs=.1,ad=.18,as_=.3,vel=.5)
add('Dulcimer Pluck','Arp/Pluck','Dulcimer martelado — aproximação','aproximacao','Cordas duplas desafinadas, brilho antigo.',w1=2,r1=3,w2=2,r2=3,d2=16,l1=.75,l2=.7,cut=2400,emp=.32,con=1.7,fd=.45,fs=.15,ad=.45,as_=.35,mode=1,rev=.2)
add('Sequence Saw Arp','Arp/Pluck','Sequenciador analógico clássico','generico','Serra curta e ressonante, pronta para step sequencer.',w1=2,r1=2,w2=2,r2=2,d2=6,l1=.82,l2=.65,cut=700,emp=.6,con=3.6,fd=.11,fs=.12,ad=.1,as_=.5)
add('Bubbly Arp','Arp/Pluck','Arpejo borbulhante — filtro elástico','generico','Bolhas de ressonância em notas curtas.',w1=3,r1=3,w2=0,r2=4,l1=.8,l2=.4,cut=500,emp=.75,con=4.0,fd=.14,fs=.1,ad=.12,as_=.5,rev=.14)
add('Night Drive Arp','Arp/Pluck','Synthwave — arpejo de estrada noturna','generico','Arpejo largo em Unison com mola.',w1=2,r1=3,w2=2,r2=3,d2=9,l1=.78,l2=.7,cut=1600,emp=.38,con=2.4,fd=.18,fs=.25,ad=.16,as_=.6,mode=2,uni=18,rev=.28,vol=.62)
add('Clockwork Pluck','Arp/Pluck','Mecanismo de relógio — pluck seco','generico','Tique-taque melódico, envelope curtíssimo.',w1=5,r1=4,w2=0,r2=4,l1=.8,l2=.5,cut=2000,emp=.55,con=2.4,fd=.07,fs=.05,ad=.07,as_=.25,drift=.5)
add('Rain Drop Pluck','Arp/Pluck','Gotas de chuva — pluck senoidal','generico','Gotas redondas com eco de mola.',w1=0,r1=4,w2=0,r2=5,l1=.82,l2=.35,cut=2400,emp=.62,con=2.0,fd=.35,fs=.08,ad=.35,as_=.25,rev=.36)
add('Funk Guitar Pluck','Arp/Pluck','Guitarra funk sintetizada — aproximação','aproximacao','Wah de filtro em notas curtas e rítmicas.',w1=4,r1=3,w2=2,r2=3,d2=4,l1=.82,l2=.55,cut=600,emp=.68,con=3.8,fd=.12,fs=.12,ad=.11,as_=.5,vel=.65)

# ---------------- PERCUSSION (+12) ----------------
add('Analog Kick','Percussion','Bumbo analógico — receita clássica','generico','Senoide grave com estalo de filtro; toque notas graves curtas.',w1=0,r1=1,w2=0,r2=2,l1=.95,l2=.5,cut=180,emp=.7,con=3.4,fd=.16,fs=0,aa=.002,ad=.22,as_=0,vol=.85)
add('Disco Kick','Percussion','Bumbo disco anos 70','generico','Kick redondo e dançante com corpo longo.',w1=0,r1=1,w2=3,r2=1,l1=.9,l2=.45,cut=220,emp=.6,con=3.0,fd=.25,fs=0,aa=.002,ad=.32,as_=0,vol=.85)
add('Noise Snare','Percussion','Caixa de noise — receita clássica','generico','Estalo de noise branco com corpo triangular.',w1=0,r1=3,l1=.45,on2=False,l2=0,noiseLevel=.85,noiseOn=True,noisePink=False,cut=2600,emp=.35,con=1.6,fd=.14,fs=0,aa=.002,ad=.16,as_=0,vol=.8)
add('Pink Snare','Percussion','Caixa rosa e gorda','generico','Caixa mais escura e encorpada com noise rosa.',w1=0,r1=2,l1=.55,on2=False,l2=0,noiseLevel=.8,noiseOn=True,noisePink=True,cut=1500,emp=.4,con=2.0,fd=.18,fs=0,aa=.002,ad=.2,as_=0,vol=.8)
add('Closed Hat','Percussion','Chimbal fechado de noise','generico','Tique metálico curtíssimo de noise branco filtrado.',on1=False,l1=0,on2=False,l2=0,noiseLevel=.7,noiseOn=True,noisePink=False,cut=7000,emp=.5,con=.6,fd=.05,fs=0,aa=.001,ad=.05,as_=0,vol=.7)
add('Open Hat','Percussion','Chimbal aberto de noise','generico','Chimbal longo e brilhante para contratempos.',on1=False,l1=0,on2=False,l2=0,noiseLevel=.65,noiseOn=True,noisePink=False,cut=6500,emp=.45,con=.7,fd=.45,fs=0,aa=.001,ad=.45,as_=0,vol=.68,rev=.12)
add('Analog Tom','Percussion','Tom analógico — receita clássica','generico','Tom redondo que segue o teclado.',w1=0,r1=2,w2=0,r2=2,d2=3,l1=.9,l2=.5,cut=500,emp=.65,con=3.2,fd=.3,fs=0,aa=.002,ad=.35,as_=0,vol=.82)
add('Conga Synth','Percussion','Conga sintetizada','generico','Pele percussiva curta e vocal.',w1=0,r1=3,w2=3,r2=3,l1=.85,l2=.35,cut=900,emp=.7,con=2.8,fd=.16,fs=0,aa=.002,ad=.18,as_=0,vel=.6)
add('Woodblock','Percussion','Bloco de madeira eletrônico','generico','Triangular aguda e seca, como woodblock.',w1=0,r1=4,on2=False,l2=0,l1=.9,cut=1800,emp=.75,con=1.8,fd=.08,fs=0,aa=.001,ad=.09,as_=0,vol=.8)
add('Cowbell Synth','Percussion','Cowbell disco — aproximação','aproximacao','Sino metálico de pista, dois osciladores desafinados.',w1=3,r1=4,w2=3,r2=4,d2=420,l1=.7,l2=.65,cut=3200,emp=.6,con=1.2,fd=.3,fs=0,aa=.002,ad=.32,as_=0,vol=.72)
add('Hand Clap Noise','Percussion','Palma de noise — aproximação','aproximacao','Estouro curto de noise rosa com mola.',on1=False,l1=0,on2=False,l2=0,noiseLevel=.9,noiseOn=True,noisePink=True,cut=2200,emp=.55,con=1.4,fd=.22,fs=0,aa=.002,ad=.24,as_=0,rev=.25,vol=.78)
add('Sub Drop Perc','Percussion','Queda de sub para transições','generico','Sub longo e pesado para viradas; nota grave e segure.',w1=0,r1=1,w2=0,r2=1,d2=2,l1=.95,l2=.6,cut=160,emp=.65,con=2.6,fa=.01,fd=.9,fs=.1,aa=.008,ad=1.0,as_=.25,vol=.85,rev=.15)

# ---------------- FX (+17) ----------------
add('Sci-Fi Sweep FX','FX','Varredura sci-fi clássica','generico','Filtro varrendo com ressonância alta, nota longa.',w1=2,r1=2,w2=2,r2=3,d2=6,l1=.78,l2=.5,cut=160,emp=.85,con=5.2,fa=1.4,fd=1.2,fs=.15,aa=.05,ad=1.6,as_=.7,rev=.25,vol=.66)
add('UFO Landing FX','FX','Disco voador — efeito clássico','generico','Descida oscilante; suba a MOD. para o balanço.',w1=0,r1=4,w2=0,r2=4,d2=5,l1=.8,l2=.5,w3=0,r3=0,d3=90,l3=0,osc3ctl=False,oscMod=True,cut=2400,emp=.6,con=2.0,fa=.3,fd=1.5,fs=.4,aa=.25,ad=1.6,as_=.75,gl=.5,glOn=True,rev=.3)
add('Alarm Bell FX','FX','Alarme eletrônico anos 70','generico','Sino de alarme insistente em notas repetidas.',w1=3,r1=4,w2=3,r2=4,d2=12,l1=.75,l2=.7,cut=2800,emp=.55,con=1.4,fd=.25,fs=.35,ad=.22,as_=.6,rev=.18)
add('Ocean Waves FX','FX','Ondas do mar — noise rosa lento','generico','Maré de noise rosa; segure uma nota e ouça respirar.',on1=False,l1=0,on2=False,l2=0,noiseLevel=.85,noiseOn=True,noisePink=True,cut=500,emp=.5,con=2.6,fa=1.2,fd=1.8,fs=.45,aa=1.0,ad=2.0,as_=.8,rev=.35,vol=.72)
add('Thunder FX','FX','Trovão sintetizado','generico','Estrondo grave de noise rosa com feedback.',on1=False,l1=0,on2=False,l2=0,noiseLevel=.9,noiseOn=True,noisePink=True,drive=3.0,cut=280,emp=.55,con=2.2,fa=.08,fd=1.6,fs=.2,aa=.06,ad=1.8,as_=.5,rev=.4,vol=.7)
add('Rain Storm FX','FX','Tempestade de noise branco','generico','Chuva forte e vento em camadas de noise.',w1=0,r1=1,l1=.35,on2=False,l2=0,noiseLevel=.8,noiseOn=True,noisePink=False,cut=1800,emp=.45,con=2.4,fa=.7,fd=1.6,fs=.5,aa=.6,ad=1.8,as_=.85,rev=.3,vol=.66)
add('Feedback Drone FX','FX','Drone de feedback — truque clássico','generico','Realimentação sustentada; cuidado com o volume ao subir o drive.',w1=2,r1=2,w2=2,r2=2,d2=9,l1=.7,l2=.65,drive=7.0,cut=650,emp=.6,con=2.0,fa=.4,fd=1.5,fs=.6,aa=.35,ad=1.6,as_=.9,vol=.5,rev=.2)
add('Ring Bell FX','FX','Sino inarmônico por osciladores desafinados','generico','Parciais estranhas de sino antigo.',w1=0,r1=4,w2=0,r2=4,d2=583,w3=0,r3=5,d3=-311,l3=.35,osc3ctl=True,l1=.75,l2=.5,cut=3400,emp=.45,con=1.4,fd=1.1,fs=.1,aa=.003,ad=1.1,as_=.25,rev=.34,vol=.68)
add('Metallic Cluster FX','FX','Cluster metálico em Poly','generico','Acorde metálico e tenso para trilhas.',w1=5,r1=3,w2=5,r2=3,d2=37,l1=.7,l2=.65,cut=2400,emp=.65,con=1.8,fa=.15,fd=1.0,fs=.4,aa=.12,ad=1.1,as_=.7,mode=1,rev=.32,vol=.62)
add('Deep Space Drone','FX','Drone espacial grave','generico','Fundo grave e lento para cenas cósmicas.',w1=2,r1=1,w2=2,r2=1,d2=11,w3=0,r3=2,l1=.72,l2=.68,l3=.4,cut=420,emp=.5,con=1.6,fa=.7,fd=2.0,fs=.65,aa=.65,ad=2.0,as_=.92,rev=.42,vol=.62)
add('Ghost Choir FX','FX','Coro fantasma em Unison','generico','Vozes desafinadas e distantes.',w1=4,r1=3,w2=0,r2=4,d2=8,l1=.65,l2=.55,cut=1100,emp=.6,con=1.2,fa=.6,fd=1.8,fs=.65,aa=.55,ad=1.8,as_=.9,mode=2,uni=34,rev=.48,vol=.56)
add('Spring Splash FX','FX','Respingo de tanque de molas','generico','Ataque percussivo afogado na mola.',w1=3,r1=3,w2=2,r2=4,l1=.78,l2=.45,cut=1700,emp=.5,con=2.6,fd=.18,fs=.12,aa=.003,ad=.2,as_=.35,rev=.65,vol=.66)
add('Dub Echo Lead FX','FX','Lead dub com mola longa','generico','Frases curtas respondidas pela mola; deixe espaço entre notas.',w1=3,r1=3,w2=2,r2=3,d2=5,l1=.78,l2=.55,cut=1300,emp=.42,con=2.4,fd=.22,fs=.3,aa=.005,ad=.25,as_=.55,gl=.07,glOn=True,rev=.55,vol=.64)
add('Noise Riser FX','FX','Subida de noise para transições','generico','Noise branco subindo pelo contour; nota longa antes do drop.',on1=False,l1=0,on2=False,l2=0,noiseLevel=.85,noiseOn=True,noisePink=False,cut=300,emp=.6,con=5.0,fa=1.6,fd=.8,fs=.5,aa=1.4,ad=1.2,as_=.85,rev=.25,vol=.66)
add('Submarine Ping FX','FX','Ping de sonar','generico','Pulso senoidal de sonar com cauda de mola.',w1=0,r1=4,on2=False,l2=0,l1=.88,cut=2000,emp=.8,con=1.6,fd=.7,fs=.05,aa=.003,ad=.7,as_=.15,rev=.45,vol=.72)
add('Broken Radio FX','FX','Rádio quebrado — noise e modulação','generico','Chiado e voz distorcida de rádio antigo; suba a MOD.',w1=4,r1=3,w2=2,r2=3,d2=23,l1=.7,l2=.55,noiseLevel=.25,noiseOn=True,noisePink=False,modMix=.7,oscMod=True,osc3ctl=False,w3=0,r3=0,d3=210,l3=0,cut=1200,emp=.7,con=2.2,fd=.3,fs=.4,aa=.01,ad=.35,as_=.7,drive=2.5,vol=.6)
add('Analog Computer FX','FX','Computador analógico — bipes e dados','generico','Bipes curtos e aleatórios em notas rápidas.',w1=3,r1=5,w2=0,r2=5,d2=17,l1=.75,l2=.45,cut=3400,emp=.55,con=1.6,fd=.09,fs=.08,aa=.002,ad=.09,as_=.3,drift=4,rev=.15)

assert len(E)==100, len(E)
# migra banco antigo: volumePhones -> reverbMix=0 (som identico)
for p in data['presets']:
    p['params'].pop('volumePhones',None)
    p['params'].setdefault('reverbMix',0)
    # reordena params como BASE
    p['params']={k:p['params'][k] for k in BASE}
names={p['name'] for p in data['presets']}
if names & {e['name'] for e in E}:
    print('banco v2 ja aplicado:', len(data['presets'])); raise SystemExit
data['presets'].extend(E)
order={'Bass':0,'Lead':1,'Keys/Pads':2,'Arp/Pluck':3,'Percussion':4,'FX':5}
data['presets'].sort(key=lambda p: order[p['category']])  # estavel dentro da categoria
data['meta']['count']=len(data['presets'])
data['meta']['bank']='Factory Presets v2'
data['meta']['notes']='params = todos os IDs do APVTS (Source/PluginProcessor.cpp), incluindo reverbMix (mola; presets antigos migrados com 0 = som identico). Choices como indice. Rodas pitch/mod nao sao parametros: mod wheel nasce em 0 — presets com vibrato trazem osc3 em LO pronto e pedem subir a MOD. na description. authenticity: original | original-familia | original-estilo | aproximacao | aproximacao-disputado | generico.'
path.write_text(json.dumps(data,ensure_ascii=False,indent=2)+'\n')
print(len(data['presets']), collections.Counter(p['category'] for p in data['presets']))

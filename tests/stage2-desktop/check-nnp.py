#!/usr/bin/env python3
"""Test the original NNP algorithm against the native library and Points UI."""
import argparse
import json
import math
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

helpers = runpy.run_path(str(Path(__file__).with_name('check-skincfg.py')))
setup = helpers['SETUP']
root = helpers['ROOT']
app = root/'user/nnp'
caption = helpers['HW']['runtime']['caption_at']
samples = ((2,2),(500,40),(110,380),(160,125),(410,345))


def stream():
    state = 0
    while True:
        state = (state*22695477+1) & 65535
        yield state/65536


def reference():
    # The demo and library each start their own linear congruential sequence.
    rng, coords = stream(), stream()
    points = [(next(coords),next(coords)) for _ in range(8)]
    layers = []
    for width, following in zip((2,3,3,2),(3,3,2,0)):
        bias, weights = [], []
        for _ in range(width):
            bias.append(2*next(rng)-1)
            weights.append([2*next(rng)-1 for _ in range(following)])
        layers.append((bias,weights))

    def feed(x,y):
        values = [[x-.5,y-.5]]
        for (_,weights),(bias,_) in zip(layers,layers[1:]):
            values.append([1/(1+math.exp(-(b+sum(v*w[k] for v,w in zip(values[-1],weights)))))
                           for k,b in enumerate(bias)])
        return values

    def pixels():
        return [bytes([0]+[int(255*v) for v in feed(x/570,y/480)[-1]]) for x,y in samples]

    initial = pixels()
    for _ in range(50000):
        idx = int(8*next(coords))
        values = feed(*points[idx])
        errors = [(idx&1)-values[-1][0],1-(idx&1)-values[-1][1]]
        for layer in (2,1,0):
            weights,bias = layers[layer][1],layers[layer+1][0]
            grads = [.01*err*v*(1-v) for err,v in zip(errors,values[layer+1])]
            errors = [sum(w*e for w,e in zip(row,errors)) for row in weights]
            for k,g in enumerate(grads):
                bias[k] += g
                for v,row in zip(values[layer],weights):
                    row[k] += v*g
    return points,initial,pixels(),layers


def check(work,bin_dir):
    expected,initial,trained,layers = reference()
    assert trained!=initial
    builder = runpy.run_path(str(root/'tools/build-fat32-image.py'))
    files = fixture_manifest(builder, root/'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN','/PROGRAMS/FILES.BIN','/PROGRAMS/NNP_POINTS.BIN','/LIB/NNP.K64')
    manifest = {path:files[path] for path in paths}
    disk = work/'test.img'
    disk.write_bytes(builder['build_image'](40,manifest,include_roms=False)[0])
    with setup['machine'](work/'guest',bin_dir,disk) as ui:
        def colors(frame):
            return [helpers['pixel'](frame,25+x,75+y) for x,y in samples]

        def picker(name):
            ui.move(900,640)
            ui.wait(name,lambda f:any(caption(f,name,x,y) for x,y in ((200,204),(328,324))),timeout=12)

        setup['AC97SND']['run_command'](ui,'nnp_points')
        ui.wait('NNP initial classification',lambda f:colors(f)==initial,timeout=35)
        def points(frame):
            return all(helpers['pixel'](frame,25+int(570*x),75+int(480*y))==
                       (b'\x00\xff\x00' if i&1 else b'\x00\x00\xff')
                       for i,(x,y) in enumerate(expected))
        ui.wait('NNP eight labeled points',points)
        ui.click(140,59)
        ui.wait('NNP trained 50000 cycles',lambda f:colors(f)==trained and caption(f,'Cycles = 50000',28,24),timeout=45)
        ui.click(85,59)
        picker('Save file')
        ui.key('f4')
        for ch in 'model.json':
            ui.key('dot' if ch=='.' else ch)
        ui.key('ret')
        ui.wait('NNP save dialog closed',lambda f:colors(f)==trained)
        ui.click(35,59)
        ui.wait('NNP reset weights',lambda f:points(f) and colors(f)!=trained,timeout=35)
        ui.click(60,59)
        picker('Open file')
        entries = helpers['FAT'](disk.read_bytes(),long_names=True).root()
        index = next(i for i,e in enumerate(entries) if e.name.lower()=='model.json')
        for _ in range(index):
            ui.key('down')
        ui.key('ret')
        ui.wait('NNP restored classification',lambda f:colors(f)==trained,timeout=35)
        ui.click(115,59)
        ui.wait('NNP regenerate points',lambda f:not points(f) and colors(f)==trained,timeout=35)
        ui.key('esc')
    model = json.loads(helpers['FAT'](disk.read_bytes(),long_names=True).read('/MODEL.JSON'))
    assert model['learningRate']==.01 and model['layers_length']==len(model['layers'])==4
    for layer,(bias,weights) in zip(model['layers'],layers):
        assert layer['c_size']==len(bias) and layer['n_size']==len(weights[0])
        assert len(layer['weights'])==(len(weights) if weights[0] else 0)
        for row,expected_row in zip([layer['biases']]+layer['weights'],[bias]+weights):
            assert len(row)==len(expected_row) and all(abs(a-b)<1e-9 for a,b in zip(row,expected_row))
    print('PASS NNP.K64 classifier, 50000 updates, save/reset/reload and point regeneration')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=root/'build/fasm2')
    parser.add_argument('--host-only',action='store_true')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-nnp-',dir='/tmp') as directory:
        work=Path(directory)
        subprocess.run([os.environ.get('CC','cc'),'-Wall','-Wextra','-Werror','-DNNP_HOST',
                        '-fsanitize=address,undefined','library.c','check.c','-lm','-o',work/'check'],
                       cwd=app,check=True)
        subprocess.run([work/'check'],check=True)
        if not args.host_only:
            check(work,args.bin_dir.resolve())

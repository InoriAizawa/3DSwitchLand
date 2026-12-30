#!/usr/bin/env python3
"""tools/symbols.py <work folder of build_module.py --keep-work> <out.so>   links the PC library again with its functions' names,
for tools/pcprof.py --code"""
import json, os, subprocess, sys
w, out = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2]); j = json.load(open(w + '/obj/flags.json')); f = j['flags']
sys.exit(subprocess.run(j['cmd'] + f[:f.index('-std=c++20')] + ['-shared', '-o', out, '@link.rsp'], cwd=w + '/obj').returncode)

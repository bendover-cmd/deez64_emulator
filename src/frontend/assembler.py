#!/usr/bin/env python3
import shlex
import sys
import ctypes
from numpy import array
from json import loads
from interpreter import parse
lib=ctypes.CDLL('./cpu.so')
with open(sys.argv[1], "r") as code:
    contents = code.readlines()
data = []
data2 = {}
program_code = []
assembled_code = []

# parse sections
for i in contents:
    i = i.strip()
    if i == "{DATA}":
        for x in range(1, len(contents)):
            if contents[x] == "{END}\n":
                break
            else:
                data.append(shlex.split(contents[x].replace(",", " ")))
    elif i == "{TEXT}":
        for x in range(contents.index("{TEXT}\n")+1, len(contents)):
            if contents[x] == "{END}\n":
                break
            else:
                program_code.append(shlex.split(contents[x].replace(",", " ")))

for n,f in data:
    data2[n]=loads(f)

# main bytecode converter loop

for i in program_code:
    try:
        assembled_code.append(parse(0,i,{}))
    except IndexError:
        assembled_code.append('S')
print(assembled_code)
"""lib.execute.argtypes = [ctypes.POINTER(ctypes.c_char_p), ctypes.c_int]
lib.execute.restype = None
arr = (ctypes.c_char_p * len(assembled_code))(
*[s.encode('utf-8') for s in assembled_code]
)
time.sleep(1)
lib.execute(arr, len(assembled_code))"""

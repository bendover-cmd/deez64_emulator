#simple python file to contain all opcodes and how to parse them
# parser.pyx
from json import loads
cdef extern from "stdlib.h":
    double strtod(const char *nptr, char **endptr)
cdef extern from "cpu.h":
    cdef struct mem_address:
        char* parent_name
        int indice
        double payload

    cdef int next_free_addr
    cdef mem_address memory[65536]


opcodes = {"mov": 'm', "add": 'a', "sub": 's', "cmp": 'c',
           "multiply": 'p', 'jump': 'j', 'write': 'w','halt':'S','load':'l','mod':'9'}
lists={
    'LOOP':['3','2','1']
}
data={
    'LABEL':"3".encode('utf-8')
}
def parse(parsing_mode,instr):
    cdef int i=0
    cdef char *end
    im='0'
    dest=instr[1][1]
    src1=instr[-2][1]
    src2=instr[-1][1]
    if parsing_mode==0:
        im='0'
        dest=instr[1][1]
        src1=instr[-2][1]
        src2=instr[-1][1]
        if instr[-1][0]=="$":
            im="$"
            dest=instr[1][1]
            src1=instr[-2][1]
            src2=instr[-1][1:]
        if instr[-1][0]=="S":
            im="s"
            dest=instr[1][1]
            src1=instr[-2][1]
            src2=instr[-1][1:]
    op = opcodes[instr[0].lower()]

    if op == 'm':
        return f'm{im}{dest}{src2}'
    elif op == 'a':
        return f'a{im}{dest}{src1}{src2}'
    elif op == 's':
        return f's{im}{dest}{src1}{src2}'
    elif op == 'c':
        return f'c{im}{dest}{src1}{src2}'
    elif op == 'p':
        return f'p{im}{dest}{src1}{src2}'
    elif op == 'j':
        src2 = instr[-1][1:]
        return f'j{src2}'
    elif op == 'w':
        if im == '$':
            src1 = instr[-1][1:]
        else:
            src1 = instr[-1][1]
        return f'w{im}{src1}'
    elif op == 'S':
        return 'S'
    elif op == 'l':
        if im == '$':
            src2 = instr[-1][1:]
        else:
            src2 = instr[-1][1]
        if len(src1)<64:
            for i in range(64-len(src1)):
                src1+=' '
        return f'l{im}{src1}{src2}\0'
        
    elif op == '9':
        return f'9{im}{dest}{src1}{src2}'
        
parse(1,['MOV','R1',"R3"])
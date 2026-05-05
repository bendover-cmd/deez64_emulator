#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cpu.h"

// Register file (floats so you can cast to other types)
double registers[10] = {0.0};
int sp;
int cr;
char subarr[64];
mem_address memory[65536];
int stack[256];
int next_free_addr = 0;

// Hash-based store/load with fixed 128 bucket
double retrieve(char mode,char* name,double value){
    unsigned long hash = 1469598103934665603ULL;
    unsigned long fnv_prime=1099511628211ULL;
    int character=0;
    switch(mode){
        case 'e':
            while((int)name[character]!=0){
                hash^=name[character];
                hash=hash*fnv_prime;
                character++;
            };
            strncpy(memory[hash%65536].parent_name,name,sizeof(name));
            memory[hash%65536].payload[memory[hash%65536].indice]=value;
            memory[hash%65536].indice++;
            return 0.0;        

        case 'd':
            while((int)name[character]!=0){
                hash^=name[character];
                hash=hash*fnv_prime;
                character++;
            };
            for(int i=0;i<128;i++){
                return memory[hash%65536].payload[i];
            };
    };
};
// String slice helper
char* slice(int start, int end, const char* arr) {
    int j = 0;
    for (int i = start; i < end && arr[i] != '\0' && j < 63; i++) {
        subarr[j++] = arr[i];
    }
    subarr[j] = '\0';
    return subarr;
}

// Execution loop
void execute(char *program[], int length) {
    for (int pc = 0; pc < length; pc++) {
        char* code = program[pc];
        char symbol = code[0];

        switch (symbol) {
            case 'm': // MOV
                switch (code[1]) {
                    case '$': {
                        char *end;
                        registers[code[2]-'0'] = strtod(&code[3], &end);
                        break;
                    }
                    case 's':
                        registers[code[2]-'0'] = stack[atoi(&code[3])];
                        break;
                    default:
                        registers[code[2]-'0'] = registers[code[3]-'0'];
                        break;
                }
                break;

            case 'a': // ADD
                switch (code[1]) {
                    case '$': {
                        char *end;
                        registers[code[2]-'0'] = registers[code[3]-'0'] + strtod(&code[4], &end);
                        break;
                    }
                    case 's':
                        registers[code[2]-'0'] = registers[code[3]-'0'] + stack[atoi(&code[3])];
                        break;
                    default:
                        registers[code[2]-'0'] = registers[code[3]-'0'] + registers[code[4]-'0'];
                        break;
                }
                break;

            case 'p': // MUL
                switch (code[1]) {
                    case '$': {
                        char *end;
                        registers[code[2]-'0'] = registers[code[3]-'0'] * strtod(&code[4], &end);
                        break;
                    }
                    case 's':
                        registers[code[2]-'0'] = registers[code[3]-'0'] * stack[atoi(&code[3])];
                        break;
                    default:
                        registers[code[2]-'0'] = registers[code[3]-'0'] * registers[code[4]-'0'];
                        break;
                }
                break;

            case 's': // SUB
                switch (code[1]) {
                    case '$': {
                        char *end;
                        registers[code[2]-'0'] = registers[code[3]-'0'] - strtod(&code[4], &end);
                        break;
                    }
                    case 's':
                        registers[code[2]-'0'] = registers[code[3]-'0'] - stack[atoi(&code[3])];
                        break;
                    default:
                        registers[code[2]-'0'] = registers[code[3]-'0'] - registers[code[4]-'0'];
                        break;
                }
                break;

            case 'w': // WRITE
                switch (code[1]) {
                    case '$':
                        printf("%s", &code[2]);
                        break;
                    case 's':
                        printf("%g", stack[atoi(&code[2])]);
                        break;
                    default:
                        printf("%g", registers[code[2]-'0']);
                        break;
                }
                break;

            case 'c': // CMP
                // simplified: compare register vs immediate/stack/reg
                switch (code[1]) {
                    case '$': {
                        char *end;
                        double right = strtod(&code[4], &end);
                        switch (code[3]) {
                            case '=': cr = (registers[code[2]-'0'] == right); break;
                            case '!': cr = (registers[code[2]-'0'] != right); break;
                            case '<': cr = (registers[code[2]-'0'] <  right); break;
                            case '>': cr = (registers[code[2]-'0'] >  right); break;
                            case ']': cr = (registers[code[2]-'0'] <= right); break;
                            case '[': cr = (registers[code[2]-'0'] >= right); break;
                        }
                        if (!cr) pc++;
                        break;
                    }
                    case 's': {
                        double right = stack[atoi(&code[4])];
                        switch (code[3]) {
                            case '=': cr = (registers[code[2]-'0'] == right); break;
                            case '!': cr = (registers[code[2]-'0'] != right); break;
                            case '<': cr = (registers[code[2]-'0'] <  right); break;
                            case '>': cr = (registers[code[2]-'0'] >  right); break;
                            case ']': cr = (registers[code[2]-'0'] <= right); break;
                            case '[': cr = (registers[code[2]-'0'] >= right); break;
                        }
                        if (!cr) pc++;
                        break;
                    }
                    default: {
                        switch (code[3]) {
                            case '=': cr = (registers[code[2]-'0'] == registers[code[4]-'0']); break;
                            case '!': cr = (registers[code[2]-'0'] != registers[code[4]-'0']); break;
                            case '<': cr = (registers[code[2]-'0'] <  registers[code[4]-'0']); break;
                            case '>': cr = (registers[code[2]-'0'] >  registers[code[4]-'0']); break;
                            case ']': cr = (registers[code[2]-'0'] <= registers[code[4]-'0']); break;
                            case '[': cr = (registers[code[2]-'0'] >= registers[code[4]-'0']); break;
                        }
                        if (!cr) pc++;
                        break;
                    }
                }
                break;

            case '9': // MOD
                switch (code[1]) {
                    case '$': {
                        char *end;
                        registers[code[2]-'0'] = (int)registers[code[3]-'0'] % (int)strtod(&code[4], &end);
                        break;
                    }
                    case 's':
                        registers[code[2]-'0'] = (int)registers[code[3]-'0'] % (int)stack[atoi(&code[4])];
                        break;
                    default:
                        registers[code[2]-'0'] = (int)registers[code[3]-'0'] % (int)registers[code[4]-'0'];
                        break;
                }
                break;

            case 'j': // JUMP
                pc = atoi(&code[1]) - 1;
                break;

            case 'S': // STOP
                return;

            case 'l': // STORE to memory
                retrieve('e', &code[4], registers[code[3]-'0']);
                break;

    
                case '8': // LOAD from memory
                registers[code[2]-'0'] = retrieve('d', &code[4],0.0);
            };
};
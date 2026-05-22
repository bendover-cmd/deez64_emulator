#ifndef CPU_H
#define CPU_H
void execute(char *program[],int length);
typedef struct 
{
    char parent_name[64];
    int indice;
    double payload;
}mem_address;
extern int next_free_addr;
extern int sp;
extern mem_address memory[65536];
extern double registers[10];
extern double stack[256];
#endif

#ifndef CPU_H
#define CPU_H
void execute(char *program[],int length);
typedef struct 
{
    char* parent_name;
    int indice;
    double payload[128];
}mem_address;
extern int next_free_addr;
extern mem_address memory[65536];
extern double registers[10];
extern double stack[256]
#endif

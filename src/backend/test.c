#include<stdio.h>
#include "cpu.h"
int main(){
    char *prog[] = {
    "m$157",       // MOV R1, 57
    "l1idinahui",     // LOAD R0 -> memory["foo"]
    "85idinahui",
    "w05"     // STORE memory["foo"] -> R1    // WRITE R1
};
execute(prog, 4);
return 0;
};
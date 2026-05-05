# DEEZ64
Emulator / VM / Bytecode Interpreter / God Knows What

## Introduction
Welcome to DEEZ64 — the world’s only piece of software with an identity crisis.  
It’s the software version of Schrödinger’s cat, except way more convoluted.  

- Is it an emulator? **Yes.**  
- Is it a bytecode interpreter like the JVM? **Maybe.**  
- Is it a virtual machine like QEMU? **Only when you’re not looking.**
### **Its up to you to decide how is this monstrosity is categorized :D**
## documentation
### **cpu.c**
the core program responsible for the execution of code is **cpu.c**,allowing it to run code similar to bytecode found in interpreters like the java virtual machine or cpython.it's interface is defined in cpu.h **cpu.h** for inclusion in other projects.there is only one module responsible for the execution of code,which is execute().execute() takes a 5 byte long string as an argument.then,it performs calculations according to how to isa is defined
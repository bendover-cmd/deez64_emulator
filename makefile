UNAME_S := $(shell uname -s)
OSNAME  := $(OS)
CC      := gcc

# Universal optimization flags (AVX1 only)
CFLAGS := -O3 -march=native -mtune=native -flto -funroll-loops -mavx -Wall -Wextra -DNDEBUG

ifeq ($(UNAME_S),Linux)
all:
    $(CC) -shared -fPIC cpu.c -o cpu.so $(CFLAGS) \
        -lraylib -lm -ldl -lpthread -lGL -lX11
clang:
    clang -shared -fPIC cpu.c -o cpu.so $(CFLAGS) \
        -lraylib -lm -ldl -lpthread -lGL -lX11
endif

ifeq ($(UNAME_S),Darwin)  # macOS
all:
    clang -dynamiclib cpu.c -o libcpu.dylib $(CFLAGS) \
        -lraylib \
        -framework OpenGL -framework Cocoa -framework IOKit \
        -framework CoreAudio -framework CoreVideo

gcc:
    gcc -dynamiclib cpu.c -o libcpu.dylib $(CFLAGS) \
        -lraylib \
        -framework OpenGL -framework Cocoa -framework IOKit \
        -framework CoreAudio -framework CoreVideo
endif

ifeq ($(OSNAME),Windows_NT)   # Windows
all:
    gcc -shared -o cpu.dll cpu.c $(CFLAGS) \
        -I C:/raylib/include -L C:/raylib/lib \
        -lraylib -lopengl32 -lgdi32 -lwinmm

clang:
    clang -shared -o cpu.dll cpu.c $(CFLAGS) \
        -I C:/raylib/include -L C:/raylib/lib \
        -lraylib -lopengl32 -lgdi32 -lwinmm
endif

# Debug build (optional)
debug:
    $(CC) -shared -fPIC cpu.c -o cpu_debug.so -O0 -g -Wall -Wextra \
        -lraylib -lm -ldl -lpthread -lGL -lX11

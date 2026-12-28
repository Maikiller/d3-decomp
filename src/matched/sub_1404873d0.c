// flags: /O2 /TP /GS-
extern "C" void a(); extern "C" void b(int);
extern "C" void sub_1404873d0(int x){ switch(x){ case 0: case 1: a(); b(1); break; } }

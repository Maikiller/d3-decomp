// flags: /O2 /TP /GS-
struct X{char p[0x190]; void* v;}; extern "C" X* g(int);
extern "C" void* sub_1408a0b20(int a){ if(a!=-1){ X* x=g(a); if(x) return x->v; } return 0; }

// flags: /O2 /TP /GS-
struct X{char p[0x54]; int v;}; extern "C" X* gx; extern "C" int g(); extern "C" int h();
extern "C" int sub_140777820(){ if(g()) return gx->v; return h(); }

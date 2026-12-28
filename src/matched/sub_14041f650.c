// flags: /O2 /TP /GS-
extern "C" char gd; extern "C" void* g(void*); extern "C" int h(void*);
extern "C" int sub_14041f650(){ int r=h(g(&gd)); return r==-1?0:r; }

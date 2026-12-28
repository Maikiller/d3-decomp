// flags: /O2 /TP /GS-
extern "C" char gd; extern "C" int g(); extern "C" void* h(void*);
extern "C" void* sub_1406ecd60(){ if(g()) return h(&gd); return 0; }

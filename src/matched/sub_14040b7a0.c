// flags: /O2 /TP /GS-
extern "C" void a(); extern "C" void b(); extern "C" char* gx; extern "C" void h(void*);
extern "C" void sub_14040b7a0(){ a(); b(); h(gx+0xf8); }

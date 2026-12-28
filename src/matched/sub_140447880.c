// flags: /O2 /TP /GS-
extern "C" void* gp; extern "C" void d(void*,unsigned);
extern "C" void sub_140447880(){ d(gp,0xc); gp=0; }

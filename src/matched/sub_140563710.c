// flags: /O2 /TP /GS-
extern "C" void* gp; extern "C" void d(void*,unsigned);
extern "C" void sub_140563710(){ d(gp,0x10); gp=0; }

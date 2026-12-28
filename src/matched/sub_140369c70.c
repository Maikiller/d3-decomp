// flags: /O2 /TP /GS-
extern "C" void* gp; extern "C" void d(void*,unsigned);
extern "C" void sub_140369c70(){ d(gp,0x24); gp=0; }

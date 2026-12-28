// flags: /O2 /TP /GS-
extern "C" void* gp; extern "C" void d(void*,unsigned);
extern "C" void sub_140453260(){ d(gp,0x4); gp=0; }

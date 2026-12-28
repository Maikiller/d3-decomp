// flags: /O2 /TP /GS-
extern "C" void* gp; extern "C" void d(void*,unsigned);
extern "C" void sub_140455140(){ d(gp,0x8); gp=0; }

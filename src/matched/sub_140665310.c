// flags: /O2 /TP /GS-
extern "C" void g(unsigned char,void*,void*,int,void*);
extern "C" void sub_140665310(unsigned char* s,int n,void* z){ g(*s,s+4,s+0x10,n,z); }

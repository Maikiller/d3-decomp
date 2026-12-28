typedef unsigned short (*F)(void*);
void f(void**o,char*s){ *(unsigned short*)(s+0x4c)=(unsigned short)(((F)(((void**)*o)[2]))(o)<<3); }

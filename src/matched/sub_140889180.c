extern void z(void*,int);
void f(void*a,char*p){ z(p,0x10); *(int*)(p+0xc)=0; }

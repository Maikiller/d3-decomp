extern void z(void*,int);
void f(void*a,char*p){ z(p,0x28); *(int*)(p+0x10)=-1; }

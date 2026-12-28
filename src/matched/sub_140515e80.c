void G(void*);
void f(char*p){G(*(void**)(p+0x20));*(void**)(p+0x20)=0;}

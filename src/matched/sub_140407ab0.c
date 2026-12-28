extern void F(void*);
extern char* g1;
void f(void){ F(g1+0xf8); F(g1+0x30); }

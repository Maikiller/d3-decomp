extern char* F(void);
extern void G(void*);
void f(void){ G(*(void**)(F()+0x18)); }

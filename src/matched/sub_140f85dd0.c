// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x1, object via lea [rbp+0x38]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C16{char a[16]; C16(); C16(int); C16(const C16&); ~C16(); int x(); void v(); const char* p();}; void gC16(const C16&); void gvC16(C16); C16 mkC16();
struct I24{int a[6]; I24(); I24(int); I24(const I24&); ~I24(); int x(); void v(); const char* p();}; void gI24(const I24&); void gvI24(I24); I24 mkI24();
I24 sub_140f85dd0(bool c0,bool c1,int a0,int a1,int a2,const C16& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); char pad[40]; sink(pad); z6(1,1,1,1,1,1); c0 ? C16().v() : (void)0; gC16(c1 ? C16(1) : C16(2)); I24 res; I24 y; sink(&y); return res; }

// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x1, object via lea [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C16{char a[16]; C16(); C16(int); C16(const C16&); ~C16(); int x(); void v(); const char* p();}; void gC16(const C16&); void gvC16(C16); C16 mkC16();
struct C40{char a[40]; C40(); C40(int); C40(const C40&); ~C40(); int x(); void v(); const char* p();}; void gC40(const C40&); void gvC40(C40); C40 mkC40();
struct L8{long long a[1]; L8(); L8(int); L8(const L8&); ~L8(); int x(); void v(); const char* p();}; void gL8(const L8&); void gvL8(L8); L8 mkL8();
void sub_140f7d340(int a0,int a1,int a2,const C40& z){ int i0=cond(); sink(&i0); char pad[80]; sink(pad); L8 o0; sink(&o0); z6(1,1,1,1,1,1); { int q = cond() ? C16().x() : 0; sink(&q); } }

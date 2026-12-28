// EH unwind funclet: conditional destructor, flag [rbp+0x38] bit 0x1, object via lea [rbp+0x78]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
struct L40{long long a[5]; L40(); L40(int); L40(const L40&); ~L40(); int x(); void v(); const char* p();}; void gL40(const L40&); void gvL40(L40); L40 mkL40();
struct L48{long long a[6]; L48(); L48(int); L48(const L48&); ~L48(); int x(); void v(); const char* p();}; void gL48(const L48&); void gvL48(L48); L48 mkL48();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
int sub_140f7f3d0(int a0,int a1,int a2,const C8& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); L40 o0; sink(&o0); I16 o1; sink(&o1); z6(1,1,1,1,1,1); use(cond() ? L48().x() : 0); use(i0); return cond(); }

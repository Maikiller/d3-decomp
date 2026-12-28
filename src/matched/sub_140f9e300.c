// EH unwind funclet: conditional destructor, flag [rbp+0x38] bit 0x1, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct C64{char a[64]; C64(); C64(int); C64(const C64&); ~C64(); int x(); void v(); const char* p();}; void gC64(const C64&); void gvC64(C64); C64 mkC64();
struct L56{long long a[7]; L56(); L56(int); L56(const L56&); ~L56(); int x(); void v(); const char* p();}; void gL56(const L56&); void gvL56(L56); L56 mkL56();
struct I48{int a[12]; I48(); I48(int); I48(const I48&); ~I48(); int x(); void v(); const char* p();}; void gI48(const I48&); void gvI48(I48); I48 mkI48();
int sub_140f9e300(int a0,int a1,int a2,const C64& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); I48 o0; sink(&o0); z5(1,1,1,1,1); if (cond() || L56().x()) use(); return cond(); }

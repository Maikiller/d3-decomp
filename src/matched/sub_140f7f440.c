// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x1, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct C48{char a[48]; C48(); C48(int); C48(const C48&); ~C48(); int x(); void v(); const char* p();}; void gC48(const C48&); void gvC48(C48); C48 mkC48();
struct L56{long long a[7]; L56(); L56(int); L56(const L56&); ~L56(); int x(); void v(); const char* p();}; void gL56(const L56&); void gvL56(L56); L56 mkL56();
C24 sub_140f7f440(int a0,int a1,const C48& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); z6(1,1,1,1,1,1); cond() && C48().x(); L56 y; sink(&y); C24 res; return res; }

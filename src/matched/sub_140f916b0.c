// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x20, object via lea [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$6 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void usep(const void*);
void z5(int,int,int,int,int);
struct C20{char a[20]; C20(); C20(int); C20(const C20&); ~C20(); int x(); void v(); const char* p();}; void gC20(const C20&); void gvC20(C20); C20 mkC20();
struct C28{char a[28]; C28(); C28(int); C28(const C28&); ~C28(); int x(); void v(); const char* p();}; void gC28(const C28&); void gvC28(C28); C28 mkC28();
struct C48{char a[48]; C48(); C48(int); C48(const C48&); ~C48(); int x(); void v(); const char* p();}; void gC48(const C48&); void gvC48(C48); C48 mkC48();
C20 sub_140f916b0(int a0,int a1,int a2,const C28& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); z5(1,1,1,1,1); cond() ? C28().v() : (void)0; gC48(cond() ? C48(1) : C48(2)); gvC28(cond() ? C28() : z); if (cond() && C48().x()) use(1); gvC28(cond() ? C28() : z); C20 res; usep(cond() ? &(const C48&)C48() : 0); if (cond() && C48().x()) use(1); return res; }

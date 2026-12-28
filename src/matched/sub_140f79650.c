// EH unwind funclet: conditional destructor, flag [rbp+0x48] bit 0x1, object via lea [rbp+0x58]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
void z7(int,int,int,int,int,int,int);
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct C48{char a[48]; C48(); C48(int); C48(const C48&); ~C48(); int x(); void v(); const char* p();}; void gC48(const C48&); void gvC48(C48); C48 mkC48();
void sub_140f79650(int a0,int a1,int a2,const C48& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); char pad[8]; sink(pad); z7(1,1,1,1,1,1,1); usep(cond() ? &(const C24&)C24() : 0); }

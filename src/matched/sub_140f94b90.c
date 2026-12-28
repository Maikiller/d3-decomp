// EH unwind funclet: conditional destructor, flag [rbp+0x40] bit 0x2, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void sink(void*);
void usep(const void*);
void z8(int,int,int,int,int,int,int,int);
struct C1{char a[1]; C1(); C1(int); C1(const C1&); ~C1(); int x(); void v(); const char* p();}; void gC1(const C1&); void gvC1(C1); C1 mkC1();
struct C48{char a[48]; C48(); C48(int); C48(const C48&); ~C48(); int x(); void v(); const char* p();}; void gC48(const C48&); void gvC48(C48); C48 mkC48();
C1 sub_140f94b90(bool c0,int a0,const C48& z){ char pad[24]; sink(pad); C1 res; z8(1,1,1,1,1,1,1,1); usep(c0 ? &(const C48&)C48() : 0); return res; }

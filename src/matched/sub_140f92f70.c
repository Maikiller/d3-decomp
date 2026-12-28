// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x40, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$8 (.text$x) of the synthetic parent below
void sink(void*);
void z6(int,int,int,int,int,int);
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct C48{char a[48]; C48(); C48(int); C48(const C48&); ~C48(); int x(); void v(); const char* p();}; void gC48(const C48&); void gvC48(C48); C48 mkC48();
struct I28{int a[7]; I28(); I28(int); I28(const I28&); ~I28(); int x(); void v(); const char* p();}; void gI28(const I28&); void gvI28(I28); I28 mkI28();
struct I72{int a[18]; I72(); I72(int); I72(const I72&); ~I72(); int x(); void v(); const char* p();}; void gI72(const I72&); void gvI72(I72); I72 mkI72();
C24 sub_140f92f70(bool c0,bool c1,bool c2,const C48& z){ char pad[8]; sink(pad); I72 o0; sink(&o0); I28 o1; sink(&o1); z6(1,1,1,1,1,1); C24 res; gC48(c0 ? C48() : z); gC48(c1 ? C48() : z); gC48(c2 ? C48() : z); return res; }

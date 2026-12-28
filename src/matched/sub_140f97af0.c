// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x20, object via lea [rbp+0x28]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$5 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
void usep(const void*);
struct C24{char a[24]; C24(); C24(int); C24(const C24&); ~C24(); int x(); void v(); const char* p();}; void gC24(const C24&); void gvC24(C24); C24 mkC24();
struct C40{char a[40]; C40(); C40(int); C40(const C40&); ~C40(); int x(); void v(); const char* p();}; void gC40(const C40&); void gvC40(C40); C40 mkC40();
struct I24{int a[6]; I24(); I24(int); I24(const I24&); ~I24(); int x(); void v(); const char* p();}; void gI24(const I24&); void gvI24(I24); I24 mkI24();
I24 sub_140f97af0(int a0,const C40& z){ int i0=cond(); sink(&i0); char pad[80]; sink(pad); gC24(cond() ? C24(1) : C24(2)); usep(cond() ? C24().p() : ""); I24 res; cond() && C24().x(); { int q = cond() ? C40().x() : 0; sink(&q); } return res; }

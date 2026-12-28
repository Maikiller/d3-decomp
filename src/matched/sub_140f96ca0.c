// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x1, object via lea [rbp+0x48]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C16{char a[16]; C16(); C16(int); C16(const C16&); ~C16(); int x(); void v(); const char* p();}; void gC16(const C16&); void gvC16(C16); C16 mkC16();
struct I4{int a[1]; I4(); I4(int); I4(const I4&); ~I4(); int x(); void v(); const char* p();}; void gI4(const I4&); void gvI4(I4); I4 mkI4();
I4 sub_140f96ca0(const C16& z){ char pad[80]; sink(pad); gvC16(cond() ? C16() : z); I4 res; return res; }

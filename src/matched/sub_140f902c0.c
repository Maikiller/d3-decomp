// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x2, object via lea [rbp+0x70]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$1 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
void z5(int,int,int,int,int);
struct C72{char a[72]; C72(); C72(int); C72(const C72&); ~C72(); int x(); void v(); const char* p();}; void gC72(const C72&); void gvC72(C72); C72 mkC72();
struct L56{long long a[7]; L56(); L56(int); L56(const L56&); ~L56(); int x(); void v(); const char* p();}; void gL56(const L56&); void gvL56(L56); L56 mkL56();
struct L72{long long a[9]; L72(); L72(int); L72(const L72&); ~L72(); int x(); void v(); const char* p();}; void gL72(const L72&); void gvL72(L72); L72 mkL72();
struct I64{int a[16]; I64(); I64(int); I64(const I64&); ~I64(); int x(); void v(); const char* p();}; void gI64(const I64&); void gvI64(I64); I64 mkI64();
L72 sub_140f902c0(bool c0,const I64& z){ L72 res; z5(1,1,1,1,1); if (c0 && C72().x()) use(1); L56 y; sink(&y); return res; }

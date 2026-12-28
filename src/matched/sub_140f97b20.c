// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x40, object via lea [rbp+0x28]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$6 (.text$x) of the synthetic parent below
void sink(void*);
struct L56{long long a[7]; L56(); L56(int); L56(const L56&); ~L56(); int x(); void v(); const char* p();}; void gL56(const L56&); void gvL56(L56); L56 mkL56();
struct I4{int a[1]; I4(); I4(int); I4(const I4&); ~I4(); int x(); void v(); const char* p();}; void gI4(const I4&); void gvI4(I4); I4 mkI4();
struct I16{int a[4]; I16(); I16(int); I16(const I16&); ~I16(); int x(); void v(); const char* p();}; void gI16(const I16&); void gvI16(I16); I16 mkI16();
I4 sub_140f97b20(bool c0,bool c1,bool c2,bool c3,bool c4,bool c5,bool c6,int a0,int a1,const L56& z){ c0 && L56().x(); I4 res; c1 && L56().x(); c2 && L56().x(); c3 && L56().x(); c4 && L56().x(); c5 && L56().x(); c6 && L56().x(); I16 y; sink(&y); return res; }

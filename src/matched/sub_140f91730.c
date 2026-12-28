// EH unwind funclet: conditional destructor, flag [rbp+0x30] bit 0x1, object via mov [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct L56{long long a[7]; L56(); L56(int); L56(const L56&); ~L56(); int x(); void v(); const char* p();}; void gL56(const L56&); void gvL56(L56); L56 mkL56();
struct I4{int a[1]; I4(); I4(int); I4(const I4&); ~I4(); int x(); void v(); const char* p();}; void gI4(const I4&); void gvI4(I4); I4 mkI4();
L56 sub_140f91730(int a0,int a1,const I4& z){ int i0=cond(); sink(&i0); L56 res; int i1=cond(); sink(&i1); z5(1,1,1,1,1); if (cond() && I4().x()) use(1); return res; }

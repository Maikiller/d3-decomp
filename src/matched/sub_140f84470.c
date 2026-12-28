// EH unwind funclet: conditional destructor, flag [rbp+0x34] bit 0x1, object via mov [rbp+0x50]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z5(int,int,int,int,int);
struct C2{char a[2]; C2(); C2(int); C2(const C2&); ~C2(); int x(); void v(); const char* p();}; void gC2(const C2&); void gvC2(C2); C2 mkC2();
struct L56{long long a[7]; L56(); L56(int); L56(const L56&); ~L56(); int x(); void v(); const char* p();}; void gL56(const L56&); void gvL56(L56); L56 mkL56();
L56 sub_140f84470(int a0,int a1,const C2& z){ char pad[8]; sink(pad); L56 res; z5(1,1,1,1,1); if (cond() || C2().x()) use(); if (cond() || C2().x()) use(); if (cond() || C2().x()) use(); return res; }

// EH unwind funclet: conditional destructor, flag [rbp+0x38] bit 0x1, object via mov [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void z6(int,int,int,int,int,int);
struct C8{char a[8]; C8(); C8(int); C8(const C8&); ~C8(); int x(); void v(); const char* p();}; void gC8(const C8&); void gvC8(C8); C8 mkC8();
struct C56{char a[56]; C56(); C56(int); C56(const C56&); ~C56(); int x(); void v(); const char* p();}; void gC56(const C56&); void gvC56(C56); C56 mkC56();
C56 sub_140f9c6e0(int a0,const C8& z){ int i0=cond(); sink(&i0); int i1=cond(); sink(&i1); int i2=cond(); sink(&i2); z6(1,1,1,1,1,1); if (cond()) use(C8().x()); else use(); if (cond()) use(C8().x()); else use(); C56 res; if (cond()) use(C8().x()); else use(); return res; }

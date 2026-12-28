// EH unwind funclet: conditional destructor, flag [rbp+0x24] bit 0x2, object via lea [rbp+0x38]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$2 (.text$x) of the synthetic parent below
void sink(void*);
int cond();
struct C12{char a[12]; C12(); C12(int); C12(const C12&); ~C12(); int x(); void v(); const char* p();}; void gC12(const C12&); void gvC12(C12); C12 mkC12();
struct C56{char a[56]; C56(); C56(int); C56(const C56&); ~C56(); int x(); void v(); const char* p();}; void gC56(const C56&); void gvC56(C56); C56 mkC56();
int sub_140f97340(int a0,int a1,int a2,const C56& z){ char pad[24]; sink(pad); C12 o0; sink(&o0); { int q = cond() ? C56().x() : 0; sink(&q); } { int q = cond() ? C56().x() : 0; sink(&q); } return cond(); }

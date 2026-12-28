// EH unwind funclet: conditional destructor, flag [rbp+0x20] bit 0x1, object via lea [rbp+0x60]
// flags: /O2 /TP /GS- /EHsc ; matched = dtor$0 (.text$x) of the synthetic parent below
void use(int);
void use();
void sink(void*);
int cond();
void use2(int,int);
struct C28{char a[28]; C28(); C28(int); C28(const C28&); ~C28(); int x(); void v(); const char* p();}; void gC28(const C28&); void gvC28(C28); C28 mkC28();
struct C56{char a[56]; C56(); C56(int); C56(const C56&); ~C56(); int x(); void v(); const char* p();}; void gC56(const C56&); void gvC56(C56); C56 mkC56();
void sub_140f95080(int a0,int a1,int a2,const C56& z){ int i0=cond(); sink(&i0); char pad[24]; sink(pad); if (cond() || C56().x()) use(); use2(cond() ? C56().x() : 0, cond() ? C56().x() : 0); cond() && C28().x(); gC28(cond() ? mkC28() : C28()); }

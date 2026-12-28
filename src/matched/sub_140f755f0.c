// EH unwind funclet (operator delete for `new S_140f755f0` when the ctor throws): [rbp+0x28], sizeof=0x288
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f755f0 (.text$x), not the parent
struct S_140f755f0 { char b[0x288]; S_140f755f0(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f755f0(long long p0,long long p1,long long p2,long long p3) { int x; u3(&x); g0(); u2(new S_140f755f0); u(p0); u(p1); u(p2); u(p3); u3(&x); }

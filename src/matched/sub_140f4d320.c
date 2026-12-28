// EH unwind funclet (operator delete for `new S_140f4d320` when the ctor throws): [rbp+0x20], sizeof=0xe90
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f4d320 (.text$x), not the parent
struct S_140f4d320 { char b[0xe90]; S_140f4d320(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f4d320(long long p0,long long p1,long long p2,long long p3) { g0(); u2(new S_140f4d320); u(p0); u(p1); u(p2); u(p3); }

// EH unwind funclet (operator delete for `new S_140f46180` when the ctor throws): [rbp+0x38], sizeof=0x90
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f46180 (.text$x), not the parent
struct S_140f46180 { char b[0x90]; S_140f46180(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f46180(long long p0) { g0(); u2(new S_140f46180); u(p0); }

// EH unwind funclet (operator delete for `new S_140f5af50` when the ctor throws): [rbp+0x38], sizeof=0x50
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f5af50 (.text$x), not the parent
struct S_140f5af50 { char b[0x50]; S_140f5af50(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5af50(long long p0) { g0(); u2(new S_140f5af50); u(p0); }

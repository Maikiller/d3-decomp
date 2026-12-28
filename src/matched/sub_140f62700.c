// EH unwind funclet (operator delete for `new S_140f62700` when the ctor throws): [rbp+0x38], sizeof=0x2368
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f62700 (.text$x), not the parent
struct S_140f62700 { char b[0x2368]; S_140f62700(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f62700(long long p0) { g0(); u2(new S_140f62700); u(p0); }

// EH unwind funclet (operator delete for `new S_140f612c0` when the ctor throws): [rbp+0x30], sizeof=0x228
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f612c0 (.text$x), not the parent
struct S_140f612c0 { char b[0x228]; S_140f612c0(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f612c0() { new S_140f612c0; }

// EH unwind funclet (operator delete for `new S_140f601c0` when the ctor throws): [rbp+0x30], sizeof=0x78
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f601c0 (.text$x), not the parent
struct S_140f601c0 { char b[0x78]; S_140f601c0(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f601c0() { new S_140f601c0; }

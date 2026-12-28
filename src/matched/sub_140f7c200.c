// EH unwind funclet (operator delete for `new S_140f7c200` when the ctor throws): [rbp+0x30], sizeof=0x40
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f7c200 (.text$x), not the parent
struct S_140f7c200 { char b[0x40]; S_140f7c200(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f7c200() { new S_140f7c200; }

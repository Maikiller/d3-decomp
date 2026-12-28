// EH unwind funclet (operator delete for `new S_140f5e080` when the ctor throws): [rbp+0x30], sizeof=0xe28
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f5e080 (.text$x), not the parent
struct S_140f5e080 { char b[0xe28]; S_140f5e080(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5e080() { new S_140f5e080; }

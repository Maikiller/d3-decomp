// EH unwind funclet (operator delete for `new S_140f5e100` when the ctor throws): [rbp+0x30], sizeof=0x860
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f5e100 (.text$x), not the parent
struct S_140f5e100 { char b[0x860]; S_140f5e100(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5e100() { new S_140f5e100; }

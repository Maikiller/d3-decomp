// EH unwind funclet (operator delete for `new S_140f62480` when the ctor throws): [rbp+0x30], sizeof=0x590
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f62480 (.text$x), not the parent
struct S_140f62480 { char b[0x590]; S_140f62480(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f62480() { new S_140f62480; }

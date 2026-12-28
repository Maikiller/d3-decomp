// EH unwind funclet (operator delete for `new S_140f46250` when the ctor throws): [rbp+0x30], sizeof=0x38
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f46250 (.text$x), not the parent
struct S_140f46250 { char b[0x38]; S_140f46250(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f46250() { new S_140f46250; }

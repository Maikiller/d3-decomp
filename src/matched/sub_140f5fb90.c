// EH unwind funclet (operator delete for `new S_140f5fb90` when the ctor throws): [rbp+0x40], sizeof=0x28
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f5fb90 (.text$x), not the parent
struct S_140f5fb90 { char b[0x28]; S_140f5fb90(); };
void g5(long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5fb90() { g5(0,0,0,0,0); u2(new S_140f5fb90); }

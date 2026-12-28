// EH unwind funclet (operator delete for `new S_140f594a0` when the ctor throws): [rbp+0x60], sizeof=0x110
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f594a0 (.text$x), not the parent
struct S_140f594a0 { char b[0x110]; S_140f594a0(); };
void g9(long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f594a0() { g9(0,0,0,0,0,0,0,0,0); u2(new S_140f594a0); }

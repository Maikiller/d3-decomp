// EH unwind funclet (operator delete for `new S_140f447d0` when the ctor throws): [rbp+0x40], sizeof=0xc0
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f447d0 (.text$x), not the parent
struct S_140f447d0 { char b[0xc0]; S_140f447d0(); };
void g5(long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f447d0() { g5(0,0,0,0,0); u2(new S_140f447d0); }

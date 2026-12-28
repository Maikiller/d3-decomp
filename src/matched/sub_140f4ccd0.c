// EH unwind funclet (operator delete for `new S_140f4ccd0` when the ctor throws): [rbp+0x40], sizeof=0xa60
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f4ccd0 (.text$x), not the parent
struct S_140f4ccd0 { char b[0xa60]; S_140f4ccd0(); };
void g5(long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f4ccd0() { g5(0,0,0,0,0); u2(new S_140f4ccd0); }

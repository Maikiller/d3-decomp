// EH unwind funclet (operator delete for `new S_140f8a730` when the ctor throws): [rbp+0x98], sizeof=0x30
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f8a730 (.text$x), not the parent
struct S_140f8a730 { char b[0x30]; S_140f8a730(); };
void g15(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f8a730(long long p0) { g15(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f8a730); u(p0); }

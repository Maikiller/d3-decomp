// EH unwind funclet (operator delete for `new S_140f8ad20` when the ctor throws): [rbp+0xc8], sizeof=0x30
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f8ad20 (.text$x), not the parent
struct S_140f8ad20 { char b[0x30]; S_140f8ad20(); };
void g21(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f8ad20(long long p0) { g21(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f8ad20); u(p0); }

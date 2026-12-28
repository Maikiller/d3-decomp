// EH unwind funclet (operator delete for `new S_140f60740` when the ctor throws): [rbp+0x68], sizeof=0x1068
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f60740 (.text$x), not the parent
struct S_140f60740 { char b[0x1068]; S_140f60740(); };
void g9(long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f60740(long long p0) { g9(0,0,0,0,0,0,0,0,0); u2(new S_140f60740); u(p0); }

// EH unwind funclet (operator delete for `new S_140f913d0` when the ctor throws): [rbp+0xa8], sizeof=0x20
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f913d0 (.text$x), not the parent
struct S_140f913d0 { char b[0x20]; S_140f913d0(); };
void g17(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f913d0(long long p0) { g17(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f913d0); u(p0); }

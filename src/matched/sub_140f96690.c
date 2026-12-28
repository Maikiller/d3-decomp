// EH unwind funclet (operator delete for `new S_140f96690` when the ctor throws): [rbp+0xc8], sizeof=0x118
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f96690 (.text$x), not the parent
struct S_140f96690 { char b[0x118]; S_140f96690(); };
void g21(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f96690(long long p0) { g21(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f96690); u(p0); }

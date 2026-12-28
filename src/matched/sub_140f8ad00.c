// EH unwind funclet (operator delete for `new S_140f8ad00` when the ctor throws): [rbp+0xd8], sizeof=0x30
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f8ad00 (.text$x), not the parent
struct S_140f8ad00 { char b[0x30]; S_140f8ad00(); };
void g23(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f8ad00(long long p0) { g23(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f8ad00); u(p0); }

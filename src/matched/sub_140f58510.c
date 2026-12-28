// EH unwind funclet (operator delete for `new S_140f58510` when the ctor throws): [rbp+0x78], sizeof=0x220
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f58510 (.text$x), not the parent
struct S_140f58510 { char b[0x220]; S_140f58510(); };
void g11(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f58510(long long p0) { g11(0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f58510); u(p0); }

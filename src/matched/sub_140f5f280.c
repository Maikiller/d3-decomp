// EH unwind funclet (operator delete for `new S_140f5f280` when the ctor throws): [rbp+0x58], sizeof=0x58
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f5f280 (.text$x), not the parent
struct S_140f5f280 { char b[0x58]; S_140f5f280(); };
void g7(long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f5f280(long long p0) { g7(0,0,0,0,0,0,0); u2(new S_140f5f280); u(p0); }

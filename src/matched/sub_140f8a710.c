// EH unwind funclet (operator delete for `new S_140f8a710` when the ctor throws): [rbp+0xa0], sizeof=0x30
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f8a710 (.text$x), not the parent
struct S_140f8a710 { char b[0x30]; S_140f8a710(); };
void g17(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f8a710() { g17(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f8a710); }

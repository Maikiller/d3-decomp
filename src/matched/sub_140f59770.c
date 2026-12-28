// EH unwind funclet (operator delete for `new S_140f59770` when the ctor throws): [rbp+0x68], sizeof=0x350
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f59770 (.text$x), not the parent
struct S_140f59770 { char b[0x350]; S_140f59770(); };
void g9(long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f59770(long long p0) { g9(0,0,0,0,0,0,0,0,0); u2(new S_140f59770); u(p0); }

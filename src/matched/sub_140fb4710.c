// EH unwind funclet (operator delete for `new S_140fb4710` when the ctor throws): [rbp+0xe0], sizeof=0x60
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140fb4710 (.text$x), not the parent
struct S_140fb4710 { char b[0x60]; S_140fb4710(); };
void g25(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140fb4710() { g25(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140fb4710); }

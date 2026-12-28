// EH unwind funclet (operator delete for `new S_140f91270` when the ctor throws): [rbp+0x88], sizeof=0x38
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f91270 (.text$x), not the parent
struct S_140f91270 { char b[0x38]; S_140f91270(); };
void g13(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f91270(long long p0) { g13(0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f91270); u(p0); }

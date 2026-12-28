// EH unwind funclet (operator delete for `new S_140f96640` when the ctor throws): [rbp+0xc0], sizeof=0xb8
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f96640 (.text$x), not the parent
struct S_140f96640 { char b[0xb8]; S_140f96640(); };
void g21(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f96640() { g21(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f96640); }

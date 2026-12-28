// EH unwind funclet (operator delete for `new S_140f924e0` when the ctor throws): [rbp+0xb0], sizeof=0x228
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f924e0 (.text$x), not the parent
struct S_140f924e0 { char b[0x228]; S_140f924e0(); };
void g19(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f924e0() { g19(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f924e0); }

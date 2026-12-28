// EH unwind funclet (operator delete for `new S_140f773b0` when the ctor throws): [rbp+0x58], sizeof=0xf8
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f773b0 (.text$x), not the parent
struct S_140f773b0 { char b[0xf8]; S_140f773b0(); };
void g7(long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f773b0(long long p0) { g7(0,0,0,0,0,0,0); u2(new S_140f773b0); u(p0); }

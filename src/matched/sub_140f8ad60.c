// EH unwind funclet (operator delete for `new S_140f8ad60` when the ctor throws): [rbp+0xb8], sizeof=0x38
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f8ad60 (.text$x), not the parent
struct S_140f8ad60 { char b[0x38]; S_140f8ad60(); };
void g19(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f8ad60(long long p0) { g19(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f8ad60); u(p0); }

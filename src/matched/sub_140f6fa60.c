// EH unwind funclet (operator delete for `new S_140f6fa60` when the ctor throws): [rbp+0x68], sizeof=0x30a0
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f6fa60 (.text$x), not the parent
struct S_140f6fa60 { char b[0x30a0]; S_140f6fa60(); };
void g9(long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f6fa60(long long p0) { g9(0,0,0,0,0,0,0,0,0); u2(new S_140f6fa60); u(p0); }

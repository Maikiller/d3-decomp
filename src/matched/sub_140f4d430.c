// EH unwind funclet (operator delete for `new S_140f4d430` when the ctor throws): [rbp+0x20], sizeof=0xf80
// flags: /O2 /TP /GS- /EHsc ; the matched function is the dtor$0 generated inside sub_140f4d430 (.text$x), not the parent
struct S_140f4d430 { char b[0xf80]; S_140f4d430(); };
void g0();
void u(long long);
void u2(void*);
void u3(void*);
void sub_140f4d430(long long p0,long long p1,long long p2,long long p3) { g0(); u2(new S_140f4d430); u(p0); u(p1); u(p2); u(p3); }

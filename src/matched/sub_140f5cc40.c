// sub_140f5cc40 (32 bytes) flags: /O2 /TP /GS- /EHsc
// EH unwind funclet (operator delete for `new S_140f5cc40` when the ctor throws): [rbp+0x90], sizeof=0x220
struct S_140f5cc40 { char b[0x220]; S_140f5cc40(); };
void g(long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long,long long);
void u(long long);
void u2(void*);
void sub_140f5cc40() { g(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0); u2(new S_140f5cc40); }

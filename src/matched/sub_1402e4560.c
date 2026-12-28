// sub_1402e4560 (30 bytes) flags: /O2 /GS- /EHa /TP
struct M { ~M(); int x; };
struct I { char p[0x98]; M m; ~I(){} };
struct O { I i; ~O(){} };
void f(O* x){ x->~O(); }

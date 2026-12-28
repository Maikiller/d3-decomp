// sub_1401ba770 (31 bytes) flags: /O2 /GS- /EHa /TP
struct M { ~M(); int x; };
struct L { char p[0x28]; M m; ~L(){} };
struct O { __int64 a; L l; ~O(){} };
void f(O* x){ x->~O(); }

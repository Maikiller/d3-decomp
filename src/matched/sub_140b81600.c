/* flags: /O2 /TP /GS- /EHsc */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
struct T; struct VT { void (*f[8])(T*, void*); }; struct T { VT *vt; }; extern T g;
void sub_140b81600(void ***p){ __try { g.vt->f[7](&g, **p); } __finally { } }

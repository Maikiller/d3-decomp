/* flags: /O2 /TP /GS- /EHsc */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
struct Q { B t; char pad[7]; char q[8]; unsigned c; unsigned d; }; extern void g(B, char*, unsigned, unsigned, unsigned);
void sub_1406d7e00(Q *p, unsigned x){ g(p->t, p->q, p->c, p->d, x); }

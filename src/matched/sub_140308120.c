/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void g(void*, int*, void**);
void sub_140308120(int a, void *b, void **p){ g(*p,&a,&b); }

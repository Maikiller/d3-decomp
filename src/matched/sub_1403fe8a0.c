/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern int a(int); extern void b(void*,int);
void *sub_1403fe8a0(void *p, int x){ b(p,a(x)); return p; }

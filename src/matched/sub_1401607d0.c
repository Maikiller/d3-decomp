/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void *a(void); extern void b(void*,int,int);
static __forceinline void w(void *s,int x){ b(s,1,x); }
void sub_1401607d0(I p){ w(a(),(int)p); }

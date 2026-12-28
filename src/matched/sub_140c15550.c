/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
typedef void (*F)(void*); extern void *a(void*,int);
void sub_140c15550(void **p){ F f=(F)p[1]; f(a(p[0], *(int*)(p+2))); }

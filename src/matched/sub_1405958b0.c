/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern int *g(void*,void*);
void sub_1405958b0(void *a, void *b, float v){ int *s=g(a,b); *s|=4; *(float*)((char*)s+0x1c)=v; }

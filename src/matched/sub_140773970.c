/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern int a(void*); extern void *b(int);
void *sub_140773970(int x, void *y){ if(x==-1) return 0; return b(a(y)); }

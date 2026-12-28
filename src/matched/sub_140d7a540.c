/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern int a(void*); extern void b(W,int);
void sub_140d7a540(char *p){ int r=a(p); b(*(W*)(p+0x19c), r); }

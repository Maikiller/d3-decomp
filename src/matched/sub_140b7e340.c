/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern B a(void*); extern void b(void*,void*,B);
void sub_140b7e340(char *p){ B r=a(p); b(*(void**)(p+0x28), p, r); }

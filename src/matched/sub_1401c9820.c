/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void a(void*); extern char *b(void); extern void d(void*,void*);
void sub_1401c9820(void *p){ a(p); d(b()+8, p); }

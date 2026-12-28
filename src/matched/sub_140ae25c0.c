/* flags: /O2 /GS- */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
typedef struct { I a,b; } T; extern void g(void*, T*);
void sub_140ae25c0(void *s, I *a, I *b){ T t; t.a=*a; t.b=*b; g(s,&t); }

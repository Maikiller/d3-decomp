/* flags: /O2 /GS- */
typedef struct { __int64 a,b; } P; typedef struct { P p; __int64 c; } T; extern void g(void*, T*);
void sub_140ae2a70(void *s, P *p, __int64 *c){ T t; t.p=*p; t.c=*c; g(s,&t); }

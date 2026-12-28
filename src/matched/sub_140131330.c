typedef __int64 s64;
typedef struct { char pad[0x58]; void *o; unsigned char b; } S;
char g(void*,void*,int*,unsigned char);
char f(S *s, void *x, s64 *p){ int t=*(int*)p; if(!g(s->o,x,&t,s->b)) return 0; *p=t; return 1; }

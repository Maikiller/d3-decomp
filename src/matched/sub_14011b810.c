typedef struct{int n;int p;void*a;char x[16];void*b;}S; char g(void*,void*);
unsigned f(void*u,void*a){struct{int n;void*a;char p[16];void*b;char c[0xa0];}s; s.n=0x30; s.b=s.c; s.a=a; if(a&&g(u,&s)) return *(unsigned*)((char*)s.b+0x38); return 0;}

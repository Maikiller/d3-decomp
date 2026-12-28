typedef struct{int n;void*a;void*b;void*c;char d[0x50];int e;char t[0x5c];}S; char g(void*,void*);
char f(void*u,void*a,int c,void**o){S s; char r; s.n=0x90; s.a=a; s.c=0; s.e=c; r=g(u,&s); if(r) *o=s.c; return r;}

typedef struct { char pad[0xc]; int h; } S;
int g(void*,int,int);
void *fm(char*,const char*,int,int);
void out(void*,void*);
extern const char fmt[];
bool f(S *s, void *a, unsigned __int64 b, void *c){ int h=g(a,(int)b,0); bool r = s->h==h; if(!r){ char buf[0x400]; out(c,fm(buf,fmt,s->h,h)); } return r; }

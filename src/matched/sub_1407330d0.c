extern void g1(void*,const char*);
extern void g2(void*,void*);
extern const char s1[];
void f(void*a,char*s,void*c){ void*p=*(void**)(s+0x18); if(!p) g1(c,s1); else g2(c,p); }

void*g1(void*); char g2(void*,void*);
char f(char*p){void*r; if(p&&(r=g1(p))!=0) return g2(r,p+0x38); return 0;}

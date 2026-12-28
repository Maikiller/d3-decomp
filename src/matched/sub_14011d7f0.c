char g1(void*); char g2(void*,void*);
char f(char*s,void*a){char r=0; if(*(unsigned*)(s+8)&0x2000) r=g1(s); if(!r&&(*(unsigned*)(s+8)&0x4000)) r=g2(s,a); return r;}

char g1(void*,unsigned,void*); char g2(void*,unsigned,void*);
char f(void*s,unsigned fl,void*a){char r=0; if(fl&0x2000) r=g1(s,fl,a); if(!r&&(fl&0x4000)) r=g2(s,fl,a); return r;}

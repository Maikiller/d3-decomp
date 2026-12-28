typedef struct O{char(**vt)(struct O*);char p[0x45];char a,b;}O;
char f(O*o){if(o->b){o->a=0; return 0;} return o->a=o->vt[1](o);}

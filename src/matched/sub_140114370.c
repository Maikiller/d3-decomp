int g(void*); typedef struct O{void(**vt)(struct O*,int);}O;
void f(O**p){O*o=*p; if(o&&!g((char*)o+8)) o->vt[0](o,1);}

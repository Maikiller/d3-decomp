struct V{float x,y,z;}; struct L{char p[0x10]; V v;};
extern char G; void F(void*,L*,void*);
void f(void*u,char*p,V*o){L l; F(&G,&l,p+0x84); o->x=l.v.x; o->y=l.v.y; o->z=l.v.z; *(long long*)((char*)o+0xc)=0; *(int*)((char*)o+0x14)=0;}

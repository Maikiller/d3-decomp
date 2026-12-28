struct G_{ char p[0x54]; int v; };
extern G_*g1;
void F(void*); void H(void*, int);
typedef void (*fn)(void*);
void f(char*o){ if(*(int*)(o+0x1dc)==g1->v){ F(o); H(o,0); } (*(fn*)(*(char**)o+0x168))(o); }

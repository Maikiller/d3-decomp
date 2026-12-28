typedef long long i64; extern void(*P)(void*,void*,void*,void*);
typedef struct{void*a,*b;int lo,hi;void*c;}R;
void f(char*s){R r; i64 t=*(i64*)(s+0x88); r.a=0; r.lo=(int)t; r.b=0; r.c=0; r.hi=(int)(t>>32); P(*(void**)(s+0x18),*(void**)(s+0x78),&r,s+0x80);}

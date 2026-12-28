typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct T{u64 parent; struct T*l; struct T*r;} T;
#define PAR(n) ((T*)((n)->parent&~1ULL))
void sub_1403ea8b0(T**it,s64 n){
 while(n>0){T*c=*it; if(c->r){c=c->r; while(c->l) c=c->l;} else {T*q=PAR(c); while(c==q->r){c=q; q=PAR(q);} if(c->r!=q) c=q;} *it=c; --n;}
 while(n<0){T*c=*it; if(!(c->parent&1) && PAR(PAR(c))==c) c=c->r; else if(c->l){T*q=c->l; while(q->r) q=q->r; c=q;} else {T*q=PAR(c); while(c==q->l){c=q; q=PAR(q);} c=q;} *it=c; ++n;}}

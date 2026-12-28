typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
extern void* v1[]; typedef struct O O; struct O{ void (**vt)(O*,int); };
typedef struct{ void**vt; O*o; u64 x;}S;
void f(S*p){ S*q=p; q->vt=v1; if(q->o){ q->o->vt[0](q->o,1); } q->x=0; }

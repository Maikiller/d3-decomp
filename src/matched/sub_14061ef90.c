typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct{float x,y,z;}V; typedef struct{char p0[0x68]; V pos; int flag;}O; typedef struct{char p[0x9f8]; O*a,*b,*c;}C;
int sub_14061ef90(C*c,V*out){ O*p=c->a; if(!p||!p->flag){ p=c->b; if(!p||!p->flag){ p=c->c; if(!p||!p->flag) return 0; } } if(out)*out=p->pos; return 1; }

typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct{char p0[0x2c]; int f;}O; typedef struct{char p[0x9f8]; O*a,*b,*c;}C;
int sub_14061fd60(C*c){ O*p=c->a; if(!p||p->f){ p=c->b; if(!p||p->f){ p=c->c; if(!p||p->f) return 0; } } return 1; }

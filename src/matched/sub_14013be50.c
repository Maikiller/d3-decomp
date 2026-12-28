typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
typedef struct V V; struct V{ void (**vt)(V*,int); };
void f(char*s,V*n,u64 c){ V*o; *(u64*)(s+0x30)=c; o=*(V**)(s+0x40); if(n!=o){ if(o) o->vt[0](o,1); *(V**)(s+0x40)=n; } }

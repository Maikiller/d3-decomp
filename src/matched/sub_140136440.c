typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
typedef struct{i64 t; int v; int pad;}E;
int f(char*s,i64 t){ E*p=*(E**)(s+0x60); int r=0; E*e=*(E**)(s+0x68);
 for(;p!=e;p++){ if(p->t>t) break; if(!*(u8*)(s+0x84)) break; r=p->v; } return r; }

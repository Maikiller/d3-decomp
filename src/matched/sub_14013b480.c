typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
int sub_140120230(void*); typedef struct V V; struct V{ void (**vt)(V*); };
int f(V*o){ int r=sub_140120230((char*)o+0xc); if(!r) o->vt[1](o); return r; }

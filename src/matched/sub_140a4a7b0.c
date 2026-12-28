/* 0x140a4a7b0 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int n; int pad[3]; int *d; } O;
int sub_140a4a7b0(O *o){ int i; if(o->n<2) return 0; for(i=1;i<o->n;i++) if(o->d[i]!=0xfffffff) return 0; return 1; }

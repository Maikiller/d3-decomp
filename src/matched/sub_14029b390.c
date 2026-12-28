typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{ char p[0x18]; u64 k; char q[0x18]; } E; typedef struct{ E *a; int n; } L;
int sub_14029b390(char *s, L *l){ int i; for(i=0;i<l->n;i++) if(l->a[i].k==*(u64*)(s+0x18)) return 1; return 0; }

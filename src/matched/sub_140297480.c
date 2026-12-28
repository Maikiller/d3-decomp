typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{int pad; int n; u8 *a[1];} L;
int sub_140297480(L *l){ int i; for(i=0;i<l->n;i++) if((l->a[i][0x18]&4) && (l->a[i][0xc94]&0x10)) return 1; return 0; }

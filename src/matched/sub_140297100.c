typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{int flag; int n; char *a[1];} L;
int sub_140297100(L *l, u64 *k)
{ if(l->flag){ int i; for(i=0;i<l->n;i++) if(*k==*(u64*)(l->a[i]+0xa60)) return 1; } return 0; }

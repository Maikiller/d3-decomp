typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct{char p[0x20]; unsigned long f;}S;
void sub_1406ce050(S*s,unsigned long b){ int m=1; m<<=b; s->f|=m; }

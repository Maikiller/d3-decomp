typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{ char p[0x18]; void *v; char q[8]; } E;
void* sub_1402689c0(char *p, int i){ if(i==-1) return 0; return (*(E**)(p+0xea0))[i].v; }

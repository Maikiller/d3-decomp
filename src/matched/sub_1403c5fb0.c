typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { int id; char p[0x7b8-4]; } E;
typedef struct { char a[0x100]; u32 n; char b[0x1c]; E *e; } M;
E *sub_1403c5fb0(M *m,int h){ if(h!=-1 && (u32)(u16)h < m->n){ E *x=&m->e[(u16)h]; return x->id!=h?(E*)0:x; } return 0; }

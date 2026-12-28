typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u64 k; u64 v; } E; typedef struct { char a[0x128]; E* p; } S; void sub_140c13130(S* s, u32 i, u64* a, u64* b){ E* e=&s->p[i*2]; *a=e[0].k; *b=e[1].k; }

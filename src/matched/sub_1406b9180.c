typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{void (*f)(void*); u64 p; u64 d[2];} E;
void* sub_1406b9180(void* r,E* a,E* b){ for(;a!=b;a++) a->f(a->d); return r; }

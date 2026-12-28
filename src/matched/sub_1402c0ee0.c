typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef void (*F)(void*, int, int, void*, void*);
void sub_1402c0ee0(F *s, void **a, int *b, int *c, void *d){ (*s)(*a,*b,*c,d,(char*)s+0x10); }

typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct L{struct L *next,*prev;} L;
char sub_140c232b0(L *h){ return h->next!=h; }

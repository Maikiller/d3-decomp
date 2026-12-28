typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct N{u8 p[0x28]; struct N *next;} N;
int sub_140c4b2b0(N *n){ int c=0; while(n){ n=n->next; c++; } return c; }

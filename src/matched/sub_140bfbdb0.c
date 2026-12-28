typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u64 a; u64 cur; u64 prev; } S; void sub_140bfbdb0(S* s){ u64 c=s->cur; s->prev=c; s->cur=c+((c+1)?1:2); }

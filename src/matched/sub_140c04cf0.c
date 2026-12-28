typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { char a[0x68]; int* p; } S; u8 sub_140c04cf0(S* s){ int* p=s->p; if(!p) return 0; return *p!=0; }

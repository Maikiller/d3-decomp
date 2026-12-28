typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p0[0x44]; u32 wsize; u8 p48[0x18]; u16 *prev; u16 *head; u8 p70[4]; u32 hsize;} S;
void sub_140c27db0(S *s){ u32 n,m; u16 *p; u32 w;
 n=s->hsize; w=s->wsize; p=&s->head[n];
 do{ m=*--p; *p=(u16)(m>=w?m-w:0); }while(--n);
 n=w; p=&s->prev[n];
 do{ m=*--p; *p=(u16)(m>=w?m-w:0); }while(--n); }

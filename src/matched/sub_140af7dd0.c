/* 0x140af7dd0 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
const u8*sub_140af7dd0(const u8*p,u32*v){ const u8*q=p; u32 b,r; int i; b=*q++; r=b; if(!(b&0x80)) goto done; r-=0x80; b=*q++; r+=b<<7; if(!(b&0x80)) goto done; r-=0x80<<7; b=*q++; r+=b<<14; if(!(b&0x80)) goto done; r-=0x80<<14; b=*q++; r+=b<<21; if(!(b&0x80)) goto done; r-=0x80<<21; b=*q++; r+=b<<28; if(!(b&0x80)) goto done; for(i=0;i<5;i++){ b=*q++; if(!(b&0x80)) goto done; } return 0; done: *v=r; return q; }

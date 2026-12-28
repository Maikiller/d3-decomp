typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140326530(char *p){ if(*(int*)p==9){ u32 v=(u32)(*(u64*)(p+0x70)/86400); if(v>=30) return 4; if(v>=7) return 3; return v<3?1:2; } return -1; }

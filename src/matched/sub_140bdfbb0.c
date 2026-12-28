typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
u8 sub_140bdfbb0(u8 a,u8 b){ if(!a) return b; if(a==11||b==11) return 11; if(a==10||b==10) return 10; if(a==13||b==13) return 13; if(a==8||b==8) return 8; if(a!=23){ if(b==23) a=23; return a; } return 23; }

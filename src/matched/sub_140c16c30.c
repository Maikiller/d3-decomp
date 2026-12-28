typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
u8 sub_140c16c30(char* p){ if(p[0]=='.'){ char c=p[1]; if(!c || (c=='.' && !p[2])) return 1; } return 0; }

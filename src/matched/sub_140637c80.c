typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
u8 sub_140637c80(char*x,char*y){ if(*(u64*)(x+0x18)==*(u64*)(y+0x18) && *(int*)(x+0x20)==*(int*)(y+0x20) && *(int*)(x+0x24)==*(int*)(y+0x24) && *(int*)(x+0x30)==*(int*)(y+0x30)) return 1; return 0; }

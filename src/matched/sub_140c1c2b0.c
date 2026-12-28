typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
int sub_140c1c2b0(char c){ if((u8)(c-'0')<=9) return c-'0'; if((u8)(c-'a')<=25) return c-'a'+10; if((u8)(c-'A')<=25) return c-'A'+10; return -1; }

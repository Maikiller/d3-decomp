typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
char sub_140c20820(u8 c){ if((u8)(c-'a')<=25 || c=='+' || c=='-' || c=='.' || (c>='0'&&c<='9') || (c>='A'&&c<='Z')) return 1; return 0; }

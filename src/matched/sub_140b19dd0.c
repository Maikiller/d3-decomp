/* 0x140b19dd0 */
/* zz[]: dead array on purpose, reproduces the unused "sub rsp,0x18" of the original */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;

int sub_140b19dd0(u32 hi,u32 lo){ u32 zz[4]={0x10000}; return (((hi-0xd800)<<10)|(lo-0xdc00))+zz[0]; }

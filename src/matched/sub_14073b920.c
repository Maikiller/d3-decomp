/* 0x14073b920 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { char p[0xc0]; int f; char q[0x5c]; char d[1]; } O;
void *sub_14073b920(O *o){ return o->f==1 ? (char*)o+0x120 : 0; }

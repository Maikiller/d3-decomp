typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
typedef __int64 i64;typedef unsigned __int64 u64;
void sub_14025e2c0(int *p, int *e)
{
    for (; p != e; p++)
        *(volatile int *)p = -1;
}

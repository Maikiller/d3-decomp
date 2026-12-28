typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
int sub_1407cf2f0(int a, int b)
{
    if (a == b || a == 0 || b == 0 || a == 1 || b == 1) return 0;
    if (a == 0xe && (u32)(b - 10) <= 3) return 0;
    if (b == 0xe && (u32)(a - 10) <= 3) return 0;
    if ((u32)(a - 15) <= 7 && (u32)(b - 2) <= 7) return 0;
    if ((u32)(a - 2) <= 7 && (u32)(b - 15) <= 7) return 0;
    return 1;
}

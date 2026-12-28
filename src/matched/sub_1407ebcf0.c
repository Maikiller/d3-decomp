typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define D(o) (*(int*)(p+(o)))
#define Q(o) (*(i64*)(p+(o)))
#define Fl(o) (*(float*)(p+(o)))
void sub_140175490(void*, int);
void sub_1407ebcf0(void *a, char *p)
{
    sub_140175490(p, 0x460);
    D(0x100) = 0; D(0x104) = 1; D(0x10c) = 0x63b; D(0x110) = 1; D(0x114) = 1; D(0x11c) = 0x63b; D(0x120) = 1;
}

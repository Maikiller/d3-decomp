typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define D(o) (*(int*)(p+(o)))
#define Q(o) (*(i64*)(p+(o)))
#define Fl(o) (*(float*)(p+(o)))
void sub_140175490(void*, int); void sub_1407d77d0(void*);
void sub_1407d7760(void *a, char *p)
{
    sub_140175490(p, 0x5c);
    D(0x10) = 0x42480000; D(0xc) = 0; D(0x30) = 0; D(0x40) = 0;
    D(0x14) = 0x3f490fdb; D(0x18) = 0x447a0000; D(0x1c) = 0x3f800000; D(0x20) = 0x3f800000;
    D(0x34) = 0x3f800000; Q(0x38) = 0x3f800000; D(0x44) = 0x40000000;
    sub_1407d77d0(p);
}

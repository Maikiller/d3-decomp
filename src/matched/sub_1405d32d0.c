typedef unsigned __int64 u64;
extern void sub_140175490(void*, int);
#define D(o) (*(unsigned*)(p+(o)))
#define Q(o) (*(u64*)(p+(o)))
int sub_1405d32d0(void* u, char* p)
{
    sub_140175490(p, 0x64);
    D(0x10) = 0x19;
    D(0xc) = 0;
    D(0x14) = 0x3f000000;
    Q(0x2c) = 0x3f800000;
    D(0x1c) = 0x3f800000;
    D(0x20) = 0x3f000000;
    D(0x24) = 0x3dcccccd;
    D(0x28) = 0x3f800000;
    D(0x18) = 0x3f800000;
    D(0x34) = 0x3fc00000;
    D(0x38) = 0x3dcccccd;
    Q(0x3c) = 0x3dcccccd;
    Q(0x44) = 0;
    D(0x4c) = 0;
    D(0x50) = 0xffffffff;
    return 0;
}

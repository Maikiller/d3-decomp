typedef unsigned __int64 u64;
extern void sub_140175490(void*, int);
#define D(o) (*(unsigned*)(p+(o)))
#define Q(o) (*(u64*)(p+(o)))
int sub_1405d0d10(void* u, char* p)
{
    sub_140175490(p, 0x9c);
    Q(0x10) = 0xffffffffffffffffULL;
    Q(0x18) = 0;
    D(0x20) = 0xb4;
    D(0x24) = 0x78;
    D(0x28) = 0xffffffff;
    Q(0x2c) = 0;
    D(0x34) = 0xb4;
    D(0x38) = 0x78;
    D(0x3c) = 0xffffffff;
    D(0x40) = 0;
    D(0x44) = 0x12c;
    return 0;
}

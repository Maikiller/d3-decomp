extern void sub_140175490(void *p, int n);
#define I(o) (*(int *)(s + (o)))

void sub_140882e90(void *a, char *s)
{
    sub_140175490(s, 0x74);
    I(0x14) = -1; I(0x18) = -1;
    I(0x1c) = 0;
    I(0xc) = -1; I(0x10) = -1;
    I(0x40) = -1; I(0x44) = -1;
    I(0x54) = -1; I(0x58) = -1;
    I(0x5c) = -1;
    I(0x48) = -1; I(0x4c) = -1;
    I(0x50) = -1;
    I(0x20) = 1; I(0x24) = 0;
    *(__int64 *)(s + 0x30) = 0;
    I(0x38) = -1;
    I(0x68) = 0;
    I(0x70) = 1;
    I(0x6c) = -1;
}

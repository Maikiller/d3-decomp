#pragma pack(4)
struct O { char pad[0xc]; int fc; int f10; __int64 f14; int f1c; __int64 f20; int f28; };
extern "C" void sub_140175490(O *, int);
extern "C" void sub_1405d9660(void *a, O *o)
{
    sub_140175490(o, 0x40);
    o->f10 = 2;
    o->fc = 0;
    o->f20 = 0;
    o->f1c = 0;
    o->f14 = 2;
    o->f28 = -1;
}

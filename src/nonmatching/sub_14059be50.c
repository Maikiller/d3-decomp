typedef unsigned __int64 u64;
extern void sub_140175490(void*, int);
typedef struct { char p[0xc]; int c; float f10, f14; int i18, i1c, i20; float f24, f28, f2c; int i30; float f34; int i38; float f3c; u64 q40, q48; float f50, f54, f58, f5c; } T;
int sub_14059be50(void* u, T* t)
{
    sub_140175490(t, 0x68);
    t->c = 0x11;
    t->i20 = 0;
    *(unsigned*)&t->f10 = 0x418ddbf5;
    t->f14 = 1.0f;
    t->i18 = 0xfffffd7f;
    t->i1c = -100;
    *(unsigned*)&t->f24 = 0x3fbeb852;
    *(unsigned*)&t->f28 = 0x3f547ae1;
    t->f2c = 1.0f;
    t->i30 = 0xfffff5d6;
    *(unsigned*)&t->f34 = 0x3c343958;
    t->i38 = 0xfffff5a8;
    *(unsigned*)&t->f3c = 0x3c343958;
    t->q40 = 0x3e800000;
    t->q48 = 0x3e800000;
    *(unsigned*)&t->f50 = 0xc1b9ea4b;
    *(unsigned*)&t->f54 = 0x459c4000;
    *(unsigned*)&t->f58 = 0x437a0000;
    *(unsigned*)&t->f5c = 0x405cd845;
    return 0;
}

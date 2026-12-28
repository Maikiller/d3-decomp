typedef void (*Callback)(void);
extern Callback *sub_1406640a0(void);
extern void sub_140665310(void);
extern void sub_1405fadd0(void);

Callback **sub_1406638e0(Callback **p)
{
    *p = sub_1406640a0();
    (*p)[0] = sub_140665310;
    (*p)[1] = sub_1405fadd0;
    return p;
}

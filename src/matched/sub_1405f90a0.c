typedef void (*Callback)(void);
extern Callback *sub_1405f95e0(void);
extern void sub_1405f9750(void);
extern void sub_1405fadd0(void);

Callback **sub_1405f90a0(Callback **p)
{
    *p = sub_1405f95e0();
    (*p)[0] = sub_1405f9750;
    (*p)[1] = sub_1405fadd0;
    return p;
}

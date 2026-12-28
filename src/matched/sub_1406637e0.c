typedef void (*Callback)(void);
extern Callback *sub_140663f30(void);
extern void sub_140665220(void);
extern void sub_1405fadd0(void);

Callback **sub_1406637e0(Callback **p)
{
    *p = sub_140663f30();
    (*p)[0] = sub_140665220;
    (*p)[1] = sub_1405fadd0;
    return p;
}

typedef void (*Callback)(void);
extern Callback *sub_1403373f0(void);
extern void sub_1405f9ab0(void);
extern void sub_140113190(void);

Callback **sub_1405f8e20(Callback **p)
{
    *p = sub_1403373f0();
    (*p)[0] = sub_1405f9ab0;
    (*p)[1] = sub_140113190;
    return p;
}

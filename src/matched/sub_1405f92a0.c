typedef void (*Callback)(void);
extern Callback *sub_1405f96d0(void);
extern void sub_1405f9940(void);
extern void sub_140113190(void);

Callback **sub_1405f92a0(Callback **p)
{
    *p = sub_1405f96d0();
    (*p)[0] = sub_1405f9940;
    (*p)[1] = sub_140113190;
    return p;
}

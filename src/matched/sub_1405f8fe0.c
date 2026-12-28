typedef void (*Callback)(void);
extern Callback *sub_1405f9530(void);
extern void sub_1405f97f0(void);
extern void sub_140113190(void);

Callback **sub_1405f8fe0(Callback **p)
{
    *p = sub_1405f9530();
    (*p)[0] = sub_1405f97f0;
    (*p)[1] = sub_140113190;
    return p;
}

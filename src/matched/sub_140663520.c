typedef void (*Callback)(void);
extern Callback *sub_140663e80(void);
extern void sub_1406651a0(void);
extern void sub_140113190(void);

Callback **sub_140663520(Callback **p)
{
    *p = sub_140663e80();
    (*p)[0] = sub_1406651a0;
    (*p)[1] = sub_140113190;
    return p;
}

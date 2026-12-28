typedef void (*Callback)(void);
extern Callback *sub_14029bf30(void);
extern void sub_140447020(void);
extern void sub_140113190(void);

Callback **sub_140445140(Callback **p)
{
    *p = sub_14029bf30();
    (*p)[0] = sub_140447020;
    (*p)[1] = sub_140113190;
    return p;
}

typedef void (*Callback)(void);
extern Callback *sub_14029c1b0(void);
extern void sub_140688740(void);
extern void sub_140113190(void);

Callback **sub_140687a80(Callback **p)
{
    *p = sub_14029c1b0();
    (*p)[0] = sub_140688740;
    (*p)[1] = sub_140113190;
    return p;
}

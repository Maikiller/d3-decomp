typedef void (*Callback)(void);
extern Callback *sub_14029c1b0(void);
extern void sub_140688800(void);
extern void sub_140113190(void);

Callback **sub_140687dc0(Callback **p)
{
    *p = sub_14029c1b0();
    (*p)[0] = sub_140688800;
    (*p)[1] = sub_140113190;
    return p;
}

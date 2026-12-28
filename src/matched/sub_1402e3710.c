typedef void (*Callback)(void);
extern Callback *sub_14029c1b0(void);
extern void sub_1402e3e20(void);
extern void sub_140113190(void);

Callback **sub_1402e3710(Callback **p)
{
    *p = sub_14029c1b0();
    (*p)[0] = sub_1402e3e20;
    (*p)[1] = sub_140113190;
    return p;
}

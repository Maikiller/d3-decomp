typedef void (*Callback)(void);
extern Callback *sub_14064e7b0(void);
extern void sub_14064f2a0(void);
extern void sub_140113190(void);

Callback **sub_14064e430(Callback **p)
{
    *p = sub_14064e7b0();
    (*p)[0] = sub_14064f2a0;
    (*p)[1] = sub_140113190;
    return p;
}

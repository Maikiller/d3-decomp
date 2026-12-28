typedef void (*Callback)(void);
extern Callback *sub_14029c1b0(void);
extern void sub_14064f1c0(void);
extern void sub_140113190(void);

Callback **sub_14064e330(Callback **p)
{
    *p = sub_14029c1b0();
    (*p)[0] = sub_14064f1c0;
    (*p)[1] = sub_140113190;
    return p;
}

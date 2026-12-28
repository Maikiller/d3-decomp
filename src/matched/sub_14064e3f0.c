typedef void (*Callback)(void);
extern Callback *sub_1402ad7d0(void);
extern void sub_14064f260(void);
extern void sub_140113190(void);

Callback **sub_14064e3f0(Callback **p)
{
    *p = sub_1402ad7d0();
    (*p)[0] = sub_14064f260;
    (*p)[1] = sub_140113190;
    return p;
}

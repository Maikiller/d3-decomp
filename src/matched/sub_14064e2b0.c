typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_14064f370(void);
extern void sub_140113190(void);

Callback **sub_14064e2b0(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_14064f370;
    (*p)[1] = sub_140113190;
    return p;
}

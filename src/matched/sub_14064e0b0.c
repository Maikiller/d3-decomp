typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_14064f150(void);
extern void sub_140113190(void);

Callback **sub_14064e0b0(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_14064f150;
    (*p)[1] = sub_140113190;
    return p;
}

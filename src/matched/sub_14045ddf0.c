typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_14045fa40(void);
extern void sub_140113190(void);

Callback **sub_14045ddf0(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_14045fa40;
    (*p)[1] = sub_140113190;
    return p;
}

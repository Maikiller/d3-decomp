typedef void (*Callback)(void);
extern Callback *sub_14030e030(void);
extern void sub_1403375c0(void);
extern void sub_140113190(void);

Callback **sub_1403370f0(Callback **p)
{
    *p = sub_14030e030();
    (*p)[0] = sub_1403375c0;
    (*p)[1] = sub_140113190;
    return p;
}

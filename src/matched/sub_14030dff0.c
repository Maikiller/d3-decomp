typedef void (*Callback)(void);
extern Callback *sub_14030e030(void);
extern void sub_14030f0b0(void);
extern void sub_140113190(void);

Callback **sub_14030dff0(Callback **p)
{
    *p = sub_14030e030();
    (*p)[0] = sub_14030f0b0;
    (*p)[1] = sub_140113190;
    return p;
}

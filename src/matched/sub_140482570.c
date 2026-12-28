typedef void (*Callback)(void);
extern Callback *sub_14030e030(void);
extern void sub_1404829f0(void);
extern void sub_140113190(void);

Callback **sub_140482570(Callback **p)
{
    *p = sub_14030e030();
    (*p)[0] = sub_1404829f0;
    (*p)[1] = sub_140113190;
    return p;
}

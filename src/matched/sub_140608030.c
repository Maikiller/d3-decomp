typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_140609560(void);
extern void sub_140113190(void);

Callback **sub_140608030(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_140609560;
    (*p)[1] = sub_140113190;
    return p;
}

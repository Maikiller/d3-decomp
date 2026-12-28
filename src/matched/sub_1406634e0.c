typedef void (*Callback)(void);
extern Callback *sub_140663e80(void);
extern void sub_140665190(void);
extern void sub_140113190(void);

Callback **sub_1406634e0(Callback **p)
{
    *p = sub_140663e80();
    (*p)[0] = sub_140665190;
    (*p)[1] = sub_140113190;
    return p;
}

typedef void (*Callback)(void);
extern Callback *sub_140430a80(void);
extern void sub_140430c00(void);
extern void sub_140113190(void);

Callback **sub_140430880(Callback **p)
{
    *p = sub_140430a80();
    (*p)[0] = sub_140430c00;
    (*p)[1] = sub_140113190;
    return p;
}

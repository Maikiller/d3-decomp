typedef void (*Callback)(void);
extern Callback *sub_140430a80(void);
extern void sub_1406aba10(void);
extern void sub_140113190(void);

Callback **sub_1406a9210(Callback **p)
{
    *p = sub_140430a80();
    (*p)[0] = sub_1406aba10;
    (*p)[1] = sub_140113190;
    return p;
}

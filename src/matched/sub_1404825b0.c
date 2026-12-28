typedef void (*Callback)(void);
extern Callback *sub_14030e030(void);
extern void sub_140482930(void);
extern void sub_140113190(void);

Callback **sub_1404825b0(Callback **p)
{
    *p = sub_14030e030();
    (*p)[0] = sub_140482930;
    (*p)[1] = sub_140113190;
    return p;
}

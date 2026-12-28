typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_140447040(void);
extern void sub_140113190(void);

Callback **sub_1404451c0(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_140447040;
    (*p)[1] = sub_140113190;
    return p;
}

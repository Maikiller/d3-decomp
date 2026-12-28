typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_140665350(void);
extern void sub_140113190(void);

Callback **sub_1406633e0(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_140665350;
    (*p)[1] = sub_140113190;
    return p;
}

typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_1405f9970(void);
extern void sub_140113190(void);

Callback **sub_1405f8ee0(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_1405f9970;
    (*p)[1] = sub_140113190;
    return p;
}

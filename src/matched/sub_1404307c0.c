typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_140430ca0(void);
extern void sub_140113190(void);

Callback **sub_1404307c0(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_140430ca0;
    (*p)[1] = sub_140113190;
    return p;
}

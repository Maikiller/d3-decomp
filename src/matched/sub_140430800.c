typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_140430be0(void);
extern void sub_140113190(void);

Callback **sub_140430800(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_140430be0;
    (*p)[1] = sub_140113190;
    return p;
}

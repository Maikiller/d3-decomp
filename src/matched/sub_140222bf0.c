typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_1402239e0(void);
extern void sub_140113190(void);

Callback **sub_140222bf0(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_1402239e0;
    (*p)[1] = sub_140113190;
    return p;
}

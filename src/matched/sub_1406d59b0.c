typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_1406d5a40(void);
extern void sub_140113190(void);

Callback **sub_1406d59b0(Callback **p)
{
    *p = sub_140223680();
    (*p)[0] = sub_1406d5a40;
    (*p)[1] = sub_140113190;
    return p;
}

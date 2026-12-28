typedef void (*Callback)(void);
extern Callback *sub_1402ad650(void);
extern void sub_1405f97a0(void);
extern void sub_140113190(void);

Callback **sub_1405f8e60(Callback **p)
{
    *p = sub_1402ad650();
    (*p)[0] = sub_1405f97a0;
    (*p)[1] = sub_140113190;
    return p;
}

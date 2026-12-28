typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_14046c220(void);
extern void sub_140113190(void);

Callback **sub_14046c0d0(Callback **p)
{
    *p = sub_1402236b0();
    (*p)[0] = sub_14046c220;
    (*p)[1] = sub_140113190;
    return p;
}

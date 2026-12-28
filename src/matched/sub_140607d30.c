typedef void (*Callback)(void);
extern Callback *sub_140608a50(void);
extern void sub_1406095e0(void);
extern void sub_140113190(void);

Callback **sub_140607d30(Callback **p)
{
    *p = sub_140608a50();
    (*p)[0] = sub_1406095e0;
    (*p)[1] = sub_140113190;
    return p;
}

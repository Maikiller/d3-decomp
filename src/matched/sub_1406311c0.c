typedef void (*Callback)(void);
extern Callback *sub_14042d640(void);
extern void sub_140631250(void);
extern void sub_140113190(void);

Callback **sub_1406311c0(Callback **p)
{
    *p = sub_14042d640();
    (*p)[0] = sub_140631250;
    (*p)[1] = sub_140113190;
    return p;
}

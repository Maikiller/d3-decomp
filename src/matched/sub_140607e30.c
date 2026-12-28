typedef void (*Callback)(void);
extern Callback *sub_1405348b0(void);
extern void sub_140609530(void);
extern void sub_140113190(void);

Callback **sub_140607e30(Callback **p)
{
    *p = sub_1405348b0();
    (*p)[0] = sub_140609530;
    (*p)[1] = sub_140113190;
    return p;
}

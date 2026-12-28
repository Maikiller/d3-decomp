typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_1405f9780(void);
extern void sub_140113190(void);

Callback **sub_1405f8ce0(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_1405f9780;
    (*p)[1] = sub_140113190;
    return p;
}

typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_1405f9a40(void);
extern void sub_140113190(void);

Callback **sub_1405f8d60(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_1405f9a40;
    (*p)[1] = sub_140113190;
    return p;
}

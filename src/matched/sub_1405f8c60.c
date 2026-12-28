typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_1405f9730(void);
extern void sub_140113190(void);

Callback **sub_1405f8c60(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_1405f9730;
    (*p)[1] = sub_140113190;
    return p;
}

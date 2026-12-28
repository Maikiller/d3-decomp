typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_140452c50(void);
extern void sub_140113190(void);

Callback **sub_140451160(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_140452c50;
    (*p)[1] = sub_140113190;
    return p;
}

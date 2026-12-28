typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_140436890(void);
extern void sub_140113190(void);

Callback **sub_140436750(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_140436890;
    (*p)[1] = sub_140113190;
    return p;
}

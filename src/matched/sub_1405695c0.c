typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_14056a1b0(void);
extern void sub_140113190(void);

Callback **sub_1405695c0(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_14056a1b0;
    (*p)[1] = sub_140113190;
    return p;
}

typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_1402f01a0(void);
extern void sub_140113190(void);

Callback **sub_1402eff60(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_1402f01a0;
    (*p)[1] = sub_140113190;
    return p;
}

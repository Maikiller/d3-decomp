typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_14032a7c0(void);
extern void sub_140113190(void);

Callback **sub_14032a700(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_14032a7c0;
    (*p)[1] = sub_140113190;
    return p;
}

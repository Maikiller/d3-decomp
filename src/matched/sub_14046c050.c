typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_14046c200(void);
extern void sub_140113190(void);

Callback **sub_14046c050(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_14046c200;
    (*p)[1] = sub_140113190;
    return p;
}

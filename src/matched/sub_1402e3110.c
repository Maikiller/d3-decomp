typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_1402e3ea0(void);
extern void sub_140113190(void);

Callback **sub_1402e3110(Callback **p)
{
    *p = sub_14019e900();
    (*p)[0] = sub_1402e3ea0;
    (*p)[1] = sub_140113190;
    return p;
}

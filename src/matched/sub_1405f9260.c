typedef void (*Callback)(void);
extern Callback *sub_1402ad7d0(void);
extern void sub_1405f9900(void);
extern void sub_140113190(void);

Callback **sub_1405f9260(Callback **p)
{
    *p = sub_1402ad7d0();
    (*p)[0] = sub_1405f9900;
    (*p)[1] = sub_140113190;
    return p;
}

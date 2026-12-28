typedef void (*Callback)(void);
extern Callback *sub_1405f9570(void);
extern void sub_1405f9980(void);
extern void sub_1402ae5e0(void);

Callback **sub_1405f9020(Callback **p)
{
    *p = sub_1405f9570();
    (*p)[0] = sub_1405f9980;
    (*p)[1] = sub_1402ae5e0;
    return p;
}

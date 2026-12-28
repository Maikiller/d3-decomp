typedef void (*Callback)(void);
extern Callback *sub_1405cab30(void);
extern void sub_1405cafd0(void);
extern void sub_1404397a0(void);

Callback **sub_1405ca650(Callback **p)
{
    *p = sub_1405cab30();
    (*p)[0] = sub_1405cafd0;
    (*p)[1] = sub_1404397a0;
    return p;
}

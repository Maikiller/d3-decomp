typedef void (*Callback)(void);
extern Callback *sub_1405348f0(void);
extern void sub_1405349f0(void);
extern void sub_1404397a0(void);

Callback **sub_140534870(Callback **p)
{
    *p = sub_1405348f0();
    (*p)[0] = sub_1405349f0;
    (*p)[1] = sub_1404397a0;
    return p;
}

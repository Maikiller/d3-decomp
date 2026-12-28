typedef void (*Callback)(void);
extern Callback *sub_1402d7440(void);
extern void sub_1402d9710(void);
extern void sub_1402da1f0(void);

Callback **sub_1402d73c0(Callback **p)
{
    *p = sub_1402d7440();
    (*p)[0] = sub_1402d9710;
    (*p)[1] = sub_1402da1f0;
    return p;
}

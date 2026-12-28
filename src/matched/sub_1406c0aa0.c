typedef void (*Callback)(void);
extern Callback *sub_1406c0c90(void);
extern void sub_1406c0d70(void);
extern void sub_1406c1530(void);

Callback **sub_1406c0aa0(Callback **p)
{
    *p = sub_1406c0c90();
    (*p)[0] = sub_1406c0d70;
    (*p)[1] = sub_1406c1530;
    return p;
}

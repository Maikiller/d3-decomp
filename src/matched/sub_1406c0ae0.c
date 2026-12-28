typedef void (*Callback)(void);
extern Callback *sub_1406c0cf0(void);
extern void sub_1406c0d80(void);
extern void sub_140639020(void);

Callback **sub_1406c0ae0(Callback **p)
{
    *p = sub_1406c0cf0();
    (*p)[0] = sub_1406c0d80;
    (*p)[1] = sub_140639020;
    return p;
}

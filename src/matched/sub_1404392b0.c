typedef void (*Callback)(void);
extern Callback *sub_1404392f0(void);
extern void sub_140439420(void);
extern void sub_1404397a0(void);

Callback **sub_1404392b0(Callback **p)
{
    *p = sub_1404392f0();
    (*p)[0] = sub_140439420;
    (*p)[1] = sub_1404397a0;
    return p;
}

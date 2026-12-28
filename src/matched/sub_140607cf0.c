typedef void (*Callback)(void);
extern Callback *sub_1406089e0(void);
extern void sub_140609670(void);
extern void sub_140225180(void);

Callback **sub_140607cf0(Callback **p)
{
    *p = sub_1406089e0();
    (*p)[0] = sub_140609670;
    (*p)[1] = sub_140225180;
    return p;
}

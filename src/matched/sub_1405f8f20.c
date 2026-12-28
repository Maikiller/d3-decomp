typedef void (*Callback)(void);
extern Callback *sub_140223630(void);
extern void sub_1405f9a50(void);
extern void sub_140225180(void);

Callback **sub_1405f8f20(Callback **p)
{
    *p = sub_140223630();
    (*p)[0] = sub_1405f9a50;
    (*p)[1] = sub_140225180;
    return p;
}

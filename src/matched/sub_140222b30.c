typedef void (*Callback)(void);
extern Callback *sub_140223630(void);
extern void sub_1402239a0(void);
extern void sub_140225180(void);

Callback **sub_140222b30(Callback **p)
{
    *p = sub_140223630();
    (*p)[0] = sub_1402239a0;
    (*p)[1] = sub_140225180;
    return p;
}

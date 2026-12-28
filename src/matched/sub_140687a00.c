typedef void (*Callback)(void);
extern Callback *sub_140223630(void);
extern void sub_140688890(void);
extern void sub_140225180(void);

Callback **sub_140687a00(Callback **p)
{
    *p = sub_140223630();
    (*p)[0] = sub_140688890;
    (*p)[1] = sub_140225180;
    return p;
}

typedef void (*Callback)(void);
extern Callback *sub_14053d380(void);
extern void sub_14053d870(void);
extern void sub_14053ef70(void);

Callback **sub_14053d210(Callback **p)
{
    *p = sub_14053d380();
    (*p)[0] = sub_14053d870;
    (*p)[1] = sub_14053ef70;
    return p;
}

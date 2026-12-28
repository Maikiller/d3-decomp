typedef void (*Callback)(void);
extern Callback *sub_14029c1b0(void);
extern void sub_140609590(void);
extern void sub_140113190(void);

Callback **sub_140607b30(Callback **p)
{
    *p = sub_14029c1b0();
    (*p)[0] = sub_140609590;
    (*p)[1] = sub_140113190;
    return p;
}

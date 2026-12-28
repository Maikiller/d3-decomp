typedef void (*Callback)(void);
extern Callback *sub_140264470(void);
extern void sub_14053d810(void);
extern void sub_140113190(void);

Callback **sub_14053d1d0(Callback **p)
{
    *p = sub_140264470();
    (*p)[0] = sub_14053d810;
    (*p)[1] = sub_140113190;
    return p;
}

typedef void (*Callback)(void);
extern Callback *sub_140478850(void);
extern void sub_140479c10(void);
extern void sub_14047a3a0(void);

Callback **sub_140478810(Callback **p)
{
    *p = sub_140478850();
    (*p)[0] = sub_140479c10;
    (*p)[1] = sub_14047a3a0;
    return p;
}

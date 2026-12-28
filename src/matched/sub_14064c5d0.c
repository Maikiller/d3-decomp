typedef void (*Callback)(void);
extern Callback *sub_14029c1b0(void);
extern void sub_14064c6a0(void);
extern void sub_140113190(void);

Callback **sub_14064c5d0(Callback **p)
{
    *p = sub_14029c1b0();
    (*p)[0] = sub_14064c6a0;
    (*p)[1] = sub_140113190;
    return p;
}

typedef void (*Callback)(void);
extern Callback *sub_14029c1b0(void);
extern void sub_14064c680(void);
extern void sub_140113190(void);

Callback **sub_14064c590(Callback **p)
{
    *p = sub_14029c1b0();
    (*p)[0] = sub_14064c680;
    (*p)[1] = sub_140113190;
    return p;
}

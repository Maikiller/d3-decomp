typedef void (*Callback)(void);
extern Callback *sub_1404585b0(void);
extern void sub_140458640(void);
extern void sub_14045a3c0(void);

Callback **sub_1404584a0(Callback **p)
{
    *p = sub_1404585b0();
    (*p)[0] = sub_140458640;
    (*p)[1] = sub_14045a3c0;
    return p;
}

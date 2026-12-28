typedef void (*Callback)(void);
extern Callback *sub_14064e6b0(void);
extern void sub_14064f3f0(void);
extern void sub_140653390(void);

Callback **sub_14064e230(Callback **p)
{
    *p = sub_14064e6b0();
    (*p)[0] = sub_14064f3f0;
    (*p)[1] = sub_140653390;
    return p;
}

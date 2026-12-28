typedef void (*Callback)(void);
extern Callback *sub_14064e750(void);
extern void sub_14064f120(void);
extern void sub_1406533c0(void);

Callback **sub_14064e270(Callback **p)
{
    *p = sub_14064e750();
    (*p)[0] = sub_14064f120;
    (*p)[1] = sub_1406533c0;
    return p;
}

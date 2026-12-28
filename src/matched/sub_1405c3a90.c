typedef void (*Callback)(void);
extern Callback *sub_1405c3ad0(void);
extern void sub_1405c3b80(void);
extern void sub_1405c4220(void);

Callback **sub_1405c3a90(Callback **p)
{
    *p = sub_1405c3ad0();
    (*p)[0] = sub_1405c3b80;
    (*p)[1] = sub_1405c4220;
    return p;
}

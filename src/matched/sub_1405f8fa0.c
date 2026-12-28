typedef void (*Callback)(void);
extern Callback *sub_1405f94d0(void);
extern void sub_1405f97d0(void);
extern void sub_1405fadb0(void);

Callback **sub_1405f8fa0(Callback **p)
{
    *p = sub_1405f94d0();
    (*p)[0] = sub_1405f97d0;
    (*p)[1] = sub_1405fadb0;
    return p;
}

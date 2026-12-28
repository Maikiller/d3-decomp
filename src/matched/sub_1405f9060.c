typedef void (*Callback)(void);
extern Callback *sub_1402ff0e0(void);
extern void sub_1405f9800(void);
extern void sub_1403012c0(void);

Callback **sub_1405f9060(Callback **p)
{
    *p = sub_1402ff0e0();
    (*p)[0] = sub_1405f9800;
    (*p)[1] = sub_1403012c0;
    return p;
}

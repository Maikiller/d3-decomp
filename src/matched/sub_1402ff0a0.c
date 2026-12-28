typedef void (*Callback)(void);
extern Callback *sub_1402ff0e0(void);
extern void sub_140300740(void);
extern void sub_1403012c0(void);

Callback **sub_1402ff0a0(Callback **p)
{
    *p = sub_1402ff0e0();
    (*p)[0] = sub_140300740;
    (*p)[1] = sub_1403012c0;
    return p;
}

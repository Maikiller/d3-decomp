typedef void (*Callback)(void);
extern Callback *sub_1402ad7d0(void);
extern void sub_1407ebea0(void);
extern void sub_140113190(void);

Callback **sub_1407ebda0(Callback **p)
{
    *p = sub_1402ad7d0();
    (*p)[0] = sub_1407ebea0;
    (*p)[1] = sub_140113190;
    return p;
}

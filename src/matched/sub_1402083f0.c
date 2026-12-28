typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_14020a750(void);
extern void sub_140113190(void);

Callback **sub_1402083f0(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_14020a750;
    (*p)[1] = sub_140113190;
    return p;
}

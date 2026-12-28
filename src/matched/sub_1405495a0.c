typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_14054acb0(void);
extern void sub_140113190(void);

Callback **sub_1405495a0(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_14054acb0;
    (*p)[1] = sub_140113190;
    return p;
}

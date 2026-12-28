typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_1405dc4b0(void);
extern void sub_140113190(void);

Callback **sub_1405dc3e0(Callback **p)
{
    *p = sub_140208c70();
    (*p)[0] = sub_1405dc4b0;
    (*p)[1] = sub_140113190;
    return p;
}

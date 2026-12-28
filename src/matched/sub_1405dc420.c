typedef void (*Callback)(void);
extern Callback *sub_1405dc460(void);
extern void sub_1405dc4f0(void);
extern void sub_140113190(void);

Callback **sub_1405dc420(Callback **p)
{
    *p = sub_1405dc460();
    (*p)[0] = sub_1405dc4f0;
    (*p)[1] = sub_140113190;
    return p;
}

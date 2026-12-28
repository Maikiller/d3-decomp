typedef void (*Callback)(void);
extern Callback *sub_1405348b0(void);
extern void sub_1405349c0(void);
extern void sub_140113190(void);

Callback **sub_140534830(Callback **p)
{
    *p = sub_1405348b0();
    (*p)[0] = sub_1405349c0;
    (*p)[1] = sub_140113190;
    return p;
}

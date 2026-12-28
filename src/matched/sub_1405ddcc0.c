typedef void (*Callback)(void);
extern Callback *sub_1405de050(void);
extern void sub_1405df3d0(void);
extern void sub_1405e6050(void);

Callback **sub_1405ddcc0(Callback **p)
{
    *p = sub_1405de050();
    (*p)[0] = sub_1405df3d0;
    (*p)[1] = sub_1405e6050;
    return p;
}

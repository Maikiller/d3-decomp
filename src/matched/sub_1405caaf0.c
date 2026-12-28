typedef void (*Callback)(void);
extern Callback *sub_1405cabb0(void);
extern void sub_1405cb000(void);
extern void sub_1405ccec0(void);

Callback **sub_1405caaf0(Callback **p)
{
    *p = sub_1405cabb0();
    (*p)[0] = sub_1405cb000;
    (*p)[1] = sub_1405ccec0;
    return p;
}

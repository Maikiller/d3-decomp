typedef void (*Callback)(void);
extern Callback *sub_1405f9650(void);
extern void sub_1405f9990(void);
extern void sub_1405fadf0(void);

Callback **sub_1405f90e0(Callback **p)
{
    *p = sub_1405f9650();
    (*p)[0] = sub_1405f9990;
    (*p)[1] = sub_1405fadf0;
    return p;
}

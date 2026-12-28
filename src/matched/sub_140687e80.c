typedef void (*Callback)(void);
extern Callback *sub_140688180(void);
extern void sub_140688830(void);
extern void sub_14068e5d0(void);

Callback **sub_140687e80(Callback **p)
{
    *p = sub_140688180();
    (*p)[0] = sub_140688830;
    (*p)[1] = sub_14068e5d0;
    return p;
}

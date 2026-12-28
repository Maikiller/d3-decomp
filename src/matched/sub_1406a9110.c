typedef void (*Callback)(void);
extern Callback *sub_140688060(void);
extern void sub_1406abc20(void);
extern void sub_1405fadf0(void);

Callback **sub_1406a9110(Callback **p)
{
    *p = sub_140688060();
    (*p)[0] = sub_1406abc20;
    (*p)[1] = sub_1405fadf0;
    return p;
}

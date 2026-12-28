typedef void (*Callback)(void);
extern Callback *sub_140688060(void);
extern void sub_140688780(void);
extern void sub_1405fadf0(void);

Callback **sub_140687b80(Callback **p)
{
    *p = sub_140688060();
    (*p)[0] = sub_140688780;
    (*p)[1] = sub_1405fadf0;
    return p;
}

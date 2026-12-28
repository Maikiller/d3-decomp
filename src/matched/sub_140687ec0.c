typedef void (*Callback)(void);
extern Callback *sub_140688200(void);
extern void sub_140688850(void);
extern void sub_14068e5f0(void);

Callback **sub_140687ec0(Callback **p)
{
    *p = sub_140688200();
    (*p)[0] = sub_140688850;
    (*p)[1] = sub_14068e5f0;
    return p;
}

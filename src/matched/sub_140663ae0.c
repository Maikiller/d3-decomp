typedef void (*Callback)(void);
extern Callback *sub_140664120(void);
extern void sub_140665360(void);
extern void sub_14066cd40(void);

Callback **sub_140663ae0(Callback **p)
{
    *p = sub_140664120();
    (*p)[0] = sub_140665360;
    (*p)[1] = sub_14066cd40;
    return p;
}

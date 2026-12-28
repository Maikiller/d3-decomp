typedef void (*Callback)(void);
extern Callback *sub_140375d30(void);
extern void sub_140375de0(void);
extern void sub_140376810(void);

Callback **sub_140375cf0(Callback **p)
{
    *p = sub_140375d30();
    (*p)[0] = sub_140375de0;
    (*p)[1] = sub_140376810;
    return p;
}

typedef void (*Callback)(void);
extern Callback *sub_140608a90(void);
extern void sub_140609600(void);
extern void sub_140614020(void);

Callback **sub_140607db0(Callback **p)
{
    *p = sub_140608a90();
    (*p)[0] = sub_140609600;
    (*p)[1] = sub_140614020;
    return p;
}

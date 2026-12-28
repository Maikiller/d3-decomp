typedef void (*Callback)(void);
extern Callback *sub_140688280(void);
extern void sub_140688910(void);
extern void sub_14068e620(void);

Callback **sub_140687f00(Callback **p)
{
    *p = sub_140688280();
    (*p)[0] = sub_140688910;
    (*p)[1] = sub_14068e620;
    return p;
}

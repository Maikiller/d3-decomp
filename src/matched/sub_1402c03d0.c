typedef void (*Callback)(void);
extern Callback *sub_1402c0710(void);
extern void sub_1402c0d60(void);
extern void sub_1402c1490(void);

Callback **f(Callback **out)
{
    *out = sub_1402c0710();
    (*out)[0] = sub_1402c0d60;
    (*out)[1] = sub_1402c1490;
    return out;
}

typedef void (*Callback)(void);
extern Callback *sub_1402c0760(void);
extern void sub_1402c0b20(void);
extern void sub_1402c14c0(void);

Callback **f(Callback **out)
{
    *out = sub_1402c0760();
    (*out)[0] = sub_1402c0b20;
    (*out)[1] = sub_1402c14c0;
    return out;
}

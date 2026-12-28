typedef void (*Callback)(void);
extern Callback *sub_1402ad650(void);
extern void sub_1402c0d00(void);
extern void sub_140113190(void);

Callback **f(Callback **out)
{
    *out = sub_1402ad650();
    (*out)[0] = sub_1402c0d00;
    (*out)[1] = sub_140113190;
    return out;
}

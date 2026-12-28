typedef void (*Callback)(void);
extern Callback *sub_140223680(void);
extern void sub_1402d2900(void);
extern void sub_140113190(void);

Callback **f(Callback **out)
{
    *out = sub_140223680();
    (*out)[0] = sub_1402d2900;
    (*out)[1] = sub_140113190;
    return out;
}

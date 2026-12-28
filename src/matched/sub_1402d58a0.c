typedef void (*Callback)(void);
extern Callback *sub_14019e900(void);
extern void sub_1402d5ab0(void);
extern void sub_140113190(void);

Callback **f(Callback **out)
{
    *out = sub_14019e900();
    (*out)[0] = sub_1402d5ab0;
    (*out)[1] = sub_140113190;
    return out;
}

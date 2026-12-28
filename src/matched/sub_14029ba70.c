typedef void (*Callback)(void);
extern Callback *sub_14029c1b0(void);
extern void sub_1402a20c0(void);
extern void sub_140113190(void);

Callback **f(Callback **out)
{
    *out = sub_14029c1b0();
    (*out)[0] = sub_1402a20c0;
    (*out)[1] = sub_140113190;
    return out;
}

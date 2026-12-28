typedef void (*Callback)(void);
extern Callback *sub_140208c70(void);
extern void sub_1402c0a20(void);
extern void sub_140113190(void);

Callback **f(Callback **out)
{
    *out = sub_140208c70();
    (*out)[0] = sub_1402c0a20;
    (*out)[1] = sub_140113190;
    return out;
}

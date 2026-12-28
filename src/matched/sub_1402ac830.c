typedef void (*Callback)(void);
extern Callback *sub_14029bf30(void);
extern void sub_1402ada10(void);
extern void sub_140113190(void);

Callback **f(Callback **out)
{
    *out = sub_14029bf30();
    (*out)[0] = sub_1402ada10;
    (*out)[1] = sub_140113190;
    return out;
}

typedef void (*Callback)(void);
extern Callback *sub_1402236b0(void);
extern void sub_1402adaf0(void);
extern void sub_140113190(void);

Callback **f(Callback **out)
{
    *out = sub_1402236b0();
    (*out)[0] = sub_1402adaf0;
    (*out)[1] = sub_140113190;
    return out;
}

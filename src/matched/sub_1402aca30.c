typedef void (*Callback)(void);
extern Callback *sub_1402ad750(void);
extern void sub_1402ada90(void);
extern void sub_140113190(void);

Callback **f(Callback **out)
{
    *out = sub_1402ad750();
    (*out)[0] = sub_1402ada90;
    (*out)[1] = sub_140113190;
    return out;
}

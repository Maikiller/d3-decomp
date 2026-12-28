typedef void (*Callback)(void);
extern Callback *sub_140208d20(void);
extern void sub_14020a770(void);
extern void sub_14020f880(void);

Callback **sub_140208b30(Callback **p)
{
    *p = sub_140208d20();
    (*p)[0] = sub_14020a770;
    (*p)[1] = sub_14020f880;
    return p;
}

typedef void (*Callback)(void);
extern Callback *sub_140634ab0(void);
extern void sub_1406358b0(void);
extern void sub_140638fb0(void);

Callback **sub_1406345a0(Callback **p)
{
    *p = sub_140634ab0();
    (*p)[0] = sub_1406358b0;
    (*p)[1] = sub_140638fb0;
    return p;
}

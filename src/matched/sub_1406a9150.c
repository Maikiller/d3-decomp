typedef void (*Callback)(void);
extern Callback *sub_1406a94c0(void);
extern void sub_1406ab7e0(void);
extern void sub_1405fadf0(void);

Callback **sub_1406a9150(Callback **p)
{
    *p = sub_1406a94c0();
    (*p)[0] = sub_1406ab7e0;
    (*p)[1] = sub_1405fadf0;
    return p;
}

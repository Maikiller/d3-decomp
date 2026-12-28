typedef void (*Callback)(void);
extern Callback *sub_1406a95e0(void);
extern void sub_1406abb70(void);
extern void sub_1406af500(void);

Callback **sub_1406a92d0(Callback **p)
{
    *p = sub_1406a95e0();
    (*p)[0] = sub_1406abb70;
    (*p)[1] = sub_1406af500;
    return p;
}

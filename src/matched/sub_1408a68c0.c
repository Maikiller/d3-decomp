extern void sub_140173530(void *pool);
extern void sub_1401756f0(void *p, void *x);
void sub_1408a68c0(char **pp, void *x)
{
    sub_140173530(*pp);
    sub_140173530(*pp + 0x30);
    sub_140173530(*pp + 0x60);
    sub_140173530(*pp + 0x90);
    sub_140173530(*pp + 0xc0);
    sub_140173530(*pp + 0xf0);
    sub_1401756f0(*pp, x);
    *pp = 0;
}

extern void *g_h;
extern void sub_1401756f0(void *, void *);
void sub_1401b3300(void *a, void **pp)
{
    sub_1401756f0(*pp, g_h);
    *pp = 0;
}

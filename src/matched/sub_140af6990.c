typedef int (*Get)(void *);
extern void sub_140b04aa0(void *, int, void *);
void sub_140af6990(void *p, void *x)
{
    sub_140b04aa0(p, (*(Get **)p)[11](p), x);
}

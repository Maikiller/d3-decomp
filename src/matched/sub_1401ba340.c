struct Holder { void *p; };
extern "C" void *sub_1401ba500(void *);
extern "C" void sub_1401ba4e0(void *, Holder, void *);
extern "C" void sub_1401ba340(void *p, void *src)
{
    Holder h = {sub_1401ba500(src)};
    sub_1401ba4e0(p, h, src);
}

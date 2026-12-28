extern "C" void sub_1406fe700(void *, int, int, int, int, int);
extern "C" void sub_1406fefc0(void *, int, void *);
extern "C" void sub_1406ffaf0(void *a, int b, void *c)
{
    sub_1406fe700(a, b, 0, 0, 0, 0);
    sub_1406fefc0(a, b, c);
}

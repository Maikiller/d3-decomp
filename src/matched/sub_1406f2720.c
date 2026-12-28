int sub_1406f3370(void **, int);
int sub_1406f4550(void **, void *);
int sub_1406f2720(void *a, void *b)
{
    void *t = a;
    if (sub_1406f3370(&t, 1) == 0xb) {
        *(void * volatile *)&t = *(void * volatile *)&t;
        return sub_1406f4550(&t, b) != 0;
    }
    return 0;
}

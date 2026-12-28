int sub_1406f3370(void **, int);
int sub_1406f4d00(void **, void *);
int sub_1406f2b20(void *a, void *b)
{
    void *t = a;
    if (sub_1406f3370(&t, 1) == 0xe) {
        *(void * volatile *)&t = *(void * volatile *)&t;
        return sub_1406f4d00(&t, b) != 0;
    }
    return 0;
}

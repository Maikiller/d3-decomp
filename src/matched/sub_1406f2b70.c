int sub_1406f3370(void **, int);
int sub_1406f5140(void **, void *);
int sub_1406f2b70(void *a, void *b)
{
    void *t = a;
    if (sub_1406f3370(&t, 1) == 0x8) {
        *(void * volatile *)&t = *(void * volatile *)&t;
        return sub_1406f5140(&t, b) != 0;
    }
    return 0;
}

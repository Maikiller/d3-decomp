int sub_1406f3370(void **, int);
int sub_1406f3f90(void **, void *);
int sub_1406f4280(void **, void *);
int sub_1406f26a0(void *input, void *arg) {
    void *p = input;
    int type = sub_1406f3370(&p, 1);
    if (!type)
        return 0;
    if (type == 9) {
        *(void *volatile *)&p = *(void *volatile *)&p;
        if (sub_1406f3f90(&p, arg))
            return 1;
        return 0;
    }
    if (type == 10) {
        *(void *volatile *)&p = *(void *volatile *)&p;
        return sub_1406f4280(&p, arg) != 0;
    }
    return 0;
}

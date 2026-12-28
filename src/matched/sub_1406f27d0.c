int sub_1406f3370(void **, int);
int sub_1406f4640(void **, void *);
int sub_1406f47e0(void **, void *);
int sub_1406f27d0(void *input, void *arg) {
    void *p = input;
    int type = sub_1406f3370(&p, 1);
    if (!type)
        return 0;
    if (type == 2) {
        *(void *volatile *)&p = *(void *volatile *)&p;
        if (sub_1406f4640(&p, arg))
            return 1;
        return 0;
    }
    if (type == 3) {
        *(void *volatile *)&p = *(void *volatile *)&p;
        return sub_1406f47e0(&p, arg) != 0;
    }
    return 0;
}

int sub_1406f3370(void **, int);
int sub_1406f3b30(void **, void *);
int sub_1406f3d50(void **, void *);
int sub_1406f2620(void *input, void *arg) {
    void *p = input;
    int type = sub_1406f3370(&p, 1);
    if (!type)
        return 0;
    if (type == 4) {
        *(void *volatile *)&p = *(void *volatile *)&p;
        if (sub_1406f3b30(&p, arg))
            return 1;
        return 0;
    }
    if (type == 5) {
        *(void *volatile *)&p = *(void *volatile *)&p;
        return sub_1406f3d50(&p, arg) != 0;
    }
    return 0;
}

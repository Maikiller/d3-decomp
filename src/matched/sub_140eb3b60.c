extern int sub_140eb4210(void **,void *,void *,float *);
int sub_140eb3b60(void **p, void *q) {
    float limit = 3.402823466e38F;
    if (!*p) return 0;
    return sub_140eb4210(p, *p, q, &limit);
}

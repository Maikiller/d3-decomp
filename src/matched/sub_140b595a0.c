extern void *sub_140b5cbc0(void *,int);
extern void sub_140b5de90(void *,void *);
void sub_140b595a0(void **p, int *x) {
    void *obj = *p;
    sub_140b5de90(obj, sub_140b5cbc0(obj, *x));
}

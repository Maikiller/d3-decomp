typedef struct {
    unsigned char data[0x10];
} Key;
typedef struct {
    void *p;
    unsigned n;
} Context;
typedef struct Sink {
    void (*write)(struct Sink*, void*, unsigned);
} Sink;
void sub_140bc5af0(void*, Sink*), sub_140b96fc0(void);
int sub_140b98010(int);
int sub_140be67e0(void*, Key*, Context*, void*, void**, void(*)(void), Sink*, int);
int sub_140b97260(char *p, Key *k, void *q, void *data, unsigned n, Sink *s, bool*retry, bool mode) {
    sub_140bc5af0(p, s);
    *retry = 0;
    Context ctx = {data, n};
    Key key = *k;
    void *result;
    int rc = sub_140be67e0(*(void**)(p+0x38), &key, &ctx, q, &result, sub_140b96fc0, s, mode*2+1);
    if (!result && !rc) s->write(s, 0, n);
    *retry = rc==0x15;
    return sub_140b98010(rc);
}

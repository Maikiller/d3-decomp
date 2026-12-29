typedef struct { int values[4]; } Result;
extern Result* sub_140b1d920(void *, void *, void *);

Result *sub_140b1ecf0(void *p, Result *out, void *arg) {
    int values[3] = {0};
    *out = *sub_140b1d920(p, arg, values);
    return out;
}

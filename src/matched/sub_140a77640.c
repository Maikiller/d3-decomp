void sub_140a77120(void *, void **);
void sub_1404badf0(void *);
void sub_140a77640(void *p) {
    void *pair[2];
    sub_140a77120(p, pair);
    if (pair[1]) sub_1404badf0(pair[1]);
}

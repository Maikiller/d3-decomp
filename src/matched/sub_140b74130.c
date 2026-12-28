void sub_140b74160(void *);
void **sub_140b74130(void **p, void *value) {
    sub_140b74160(p);
    *p = value;
    return p;
}

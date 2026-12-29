void *sub_14077d270(int);
void sub_14077ad40(void *, void *, int);
void *sub_14077ad60(void *p, int id, int flags) {
    void *item = sub_14077d270(id);
    sub_14077ad40(p, item, flags);
    return p;
}

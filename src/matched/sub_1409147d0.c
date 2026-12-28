extern void *sub_1409132f0(char *,void *), *sub_140910da0(char *,void *);
void *sub_1409147d0(char *p,void *key,void *v) {
    void *result = sub_1409132f0(p + 0x20,key);
    if (!result) result = sub_140910da0(p + 0x20,v);
    return result;
}

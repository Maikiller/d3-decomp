extern void *sub_1409132f0(char *,void *), *sub_140910da0(char *,void *);
void *sub_140914780(char *p,void *key,void *v) {
    void *result = sub_1409132f0(p + 0x48,key);
    if (!result) result = sub_140910da0(p + 0x48,v);
    return result;
}

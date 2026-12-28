struct Result { void *value; char rest[0x18]; };
void sub_140ed5660(void *, struct Result *, void *);
_Bool sub_140ed5190(void *p, void *key) {
    struct Result result;
    sub_140ed5660(p, &result, key);
    return result.value != 0;
}

void sub_14010fb00(void*, const void*, int); void sub_140110d00(void*); void *sub_140116090(void*);
void *sub_1401ba500(const char *s) {
    char buf[0x201];
    if (!*s) return 0;
    sub_14010fb00(buf, s, 0x201);
    sub_140110d00(buf);
    return sub_140116090(buf);
}

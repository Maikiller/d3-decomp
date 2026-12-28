extern const char s_140febe00[];
void sub_1401ba430(void*, void*, const char*); int sub_14019cd20(void*); void *sub_140197f60(void*); void sub_1403be680(void*); void sub_140200510(void*);
void sub_140200490(char *o) {
    char buf[0x210];
    sub_1401ba430(buf, *(char**)(o + 8) + 0x30, s_140febe00);
    if (sub_14019cd20(buf)) sub_1403be680(sub_140197f60(buf));
    sub_140200510(o);
}

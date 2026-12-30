extern "C" char g_140fcbef8[];
struct sub_1401462b0 { sub_1401462b0(char **, void *, void *); ~sub_1401462b0(); };
struct Mark { Mark() {} ~Mark() {} };
struct sub_140146650 : sub_1401462b0 {
    void *table;
    Mark mark;
    sub_140146650(char **);
};
sub_140146650::sub_140146650(char **src)
    : sub_1401462b0(src, *(char **)(*(char **)(*src + 0x90) + 0x30), *(char **)(*src)) {
    table = g_140fcbef8;
}

extern "C" void sub_140af9030(int, unsigned char, void *);
struct Fields {
    char *data;
    void sub_140b04570(void *);
};

extern "C" void sub_1407baf80(char *p, void *out) {
    if (*(unsigned *)(p + 0x10) & 1)
        sub_140af9030(1, *(unsigned char *)(p + 0x18), out);
    Fields *fields = (Fields *)(p + 0x8);
    if (fields->data && *(__int64 *)(fields->data + 0x8))
        fields->sub_140b04570(out);
}

struct Tag {};
extern "C" void sub_140298cb0(char *, char *, Tag);
void sub_14064b6e0(char *p) {
    char *data = *(char **)p;
    sub_140298cb0(data, data + *(unsigned __int64 *)(p + 0x8) * 0x38, Tag());
    *(unsigned __int64 *)(p + 0x8) = 0;
}

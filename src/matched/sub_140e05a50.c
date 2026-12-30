struct Entry { int f[10]; };
struct Vec {
    Entry *data; unsigned __int64 size;
    Entry *end() { return data + size; }
};
extern "C" Entry *sub_140e051e0(char *);
extern "C" Entry *sub_140e05a50(char *p) {
    Entry *it = sub_140e051e0(p);
    return it != ((Vec *)(p + 0x80))->end() ? it : 0;
}

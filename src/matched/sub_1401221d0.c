struct V { unsigned size, major, minor; char rest[0x88]; };
extern "C" int (*g_140fc17c0)(V *);
extern "C" bool sub_1401221d0() {
    V v;
    v.size = 0x94;
    g_140fc17c0(&v);
    return v.major >= 6 || (v.major == 5 && v.minor >= 1);
}

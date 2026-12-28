struct Conn;
typedef int (*Fn)(Conn *, unsigned, void *, int);
extern "C" void sub_140d706e0(void *, const char *, const char *);
extern "C" char g_1411d2ed0;
extern "C" void sub_140da9360(char *c, void *data) {
    if (!(*(Fn *)(c + 0x290))((Conn *)c, 0x706f7374, data, 0))
        sub_140d706e0(data, &g_1411d2ed0, c + 0x25c);
}

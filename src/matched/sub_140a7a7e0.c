extern char g_14115b370[], g_14115b318[];
struct Object { virtual ~Object(); };
struct Base {
    char *table;
    ~Base() { table = g_14115b318; }
};
struct sub_140a7a7e0 : Base {
    Object *obj;
    ~sub_140a7a7e0();
};
sub_140a7a7e0::~sub_140a7a7e0() {
    table = g_14115b370;
    delete obj;
}

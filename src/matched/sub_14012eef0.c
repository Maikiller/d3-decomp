extern "C" char g_140fc9e58[];
struct Obj { virtual ~Obj(); };
struct Holder {
    Obj *value;
    void *other;
    ~Holder() { if (value) delete value; other = 0; }
};
struct sub_14012eef0 {
    void *table;
    Holder h;
    ~sub_14012eef0();
};
sub_14012eef0::~sub_14012eef0() {
    table = g_140fc9e58;
}

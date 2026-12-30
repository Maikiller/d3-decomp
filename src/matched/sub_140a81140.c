extern "C" {
    extern char g_14115bd70[];
    void sub_1405dc880(void *);
    void sub_140175be0(void *);
}
struct Storage {
    void *data;
    __int64 size, capacity, position, limit;
    ~Storage() { if (capacity >= 0) sub_140175be0(data); }
};
struct Payload {
    Storage storage;
    void *tail;
    ~Payload() { sub_1405dc880(&tail); }
};
struct Object {
    void *table;
    Payload payload;
    ~Object();
};
Object::~Object() { table = g_14115bd70; }

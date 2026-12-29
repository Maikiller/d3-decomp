extern "C" int sub_140120230(void *);
extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, ...);
struct Resource {
    void *data;
    void (*destroy)(void *);
    __int64 refs;
    char payload[1];
};
struct Handle {
    Resource *ptr;
    ~Handle() {
        if (ptr) {
            if (!sub_140120230(&ptr->refs)) {
                Resource *p = ptr;
                void (*d)(void *) = p->destroy;
                d((char *)p + 0x18);
                sub_140175470(p);
            }
            ptr = 0;
        }
    }
};
struct Storage {
    void *volatile data;
    __int64 length, capacity;
    char local[8];
    ~Storage() {
        if (capacity >= 0) {
            sub_140175be0(data);
            data = 0;
        }
    }
};
struct Resolver {
    void *context;
    Storage storage;
    Handle a, b;
    virtual ~Resolver();
};
Resolver::~Resolver() {}

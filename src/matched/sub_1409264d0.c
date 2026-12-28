extern "C" void sub_140175be0(void *);
struct Member {
    void *data;
    __int64 count, capacity;
    ~Member() { if (capacity >= 0) { sub_140175be0(data); data = 0; } }
};
struct Owner { Member member; ~Owner(); };
Owner::~Owner() {}

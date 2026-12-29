extern "C" void sub_140175be0(void *, int, const char *, int, const char *);
extern "C" char g_140fc6ead[];
struct String {
    union { char *ptr; char buf[16]; };
    unsigned __int64 length, capacity;
    ~String() {
        if (capacity > 0xf)
            sub_140175be0(ptr, 0, g_140fc6ead, 0, g_140fc6ead);
        length = 0;
        capacity = 0xf;
        buf[0] = 0;
    }
};
struct sub_14012f270 { ~sub_14012f270(); };
struct sub_14012e940 { String str; sub_14012f270 member; ~sub_14012e940(); };
sub_14012e940::~sub_14012e940() {}

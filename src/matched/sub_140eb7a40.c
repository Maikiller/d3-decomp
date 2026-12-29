extern "C" char g_14120ba30[];
extern "C" __declspec(dllimport) void sub_140fc2100(void *);
struct sub_140eb7a40 {
    void *table, *handle;
    ~sub_140eb7a40();
};
sub_140eb7a40::~sub_140eb7a40() {
    table = g_14120ba30;
    if (handle) {
        sub_140fc2100(handle);
        handle = 0;
    }
}

extern "C" void (*g_140fc1a10)(void *);
struct sub_140c145d0 {
    char **owner;
    bool active;
    ~sub_140c145d0();
};
sub_140c145d0::~sub_140c145d0() {
    if (active) {
        g_140fc1a10(*(void **)(*owner + 0x10));
        *(__int64 *)(*owner + 0x10) = -1;
    }
}

extern void (*g_140fc2240)(void *);
struct sub_140381a90 {
    char *data;
    ~sub_140381a90();
};

sub_140381a90::~sub_140381a90() {
    if (data != (char *)this + 0x8)
        g_140fc2240(data);
}

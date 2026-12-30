extern char g_1410ba808[];
extern "C" void sub_1407d6cd0(void *);
struct sub_1407d6a30 {
    char * table;
    struct Storage {
        __int64 a, b, c, d;
        char flag;
        Storage() : a(0), b(0), c(0), d(0), flag(0) {}
        ~Storage();
    } storage;
    sub_1407d6a30();
};
sub_1407d6a30::sub_1407d6a30() : table(g_1410ba808), storage() {
    sub_1407d6cd0(this);
}

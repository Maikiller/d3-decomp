struct sub_1402ae450 {
    char storage[0x40];
    ~sub_1402ae450();
};
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
};
struct Finisher { void sub_140ad1230(sub_140ad10f0 &); };
struct sub_140a4bd00 {
    char storage[0x68];
    sub_140a4bd00();
    void *operator new(size_t);
    void operator delete(void *);
};
extern "C" {
extern bool g_14180a109;
extern sub_140a4bd00 *g_14180a0f0;
extern const char g_141158430[], g_141089a30[];
bool sub_140ad1680(), sub_140ad1670();
void sub_140ad19e0(int, int, const char *);
void *sub_140175460(size_t);
void sub_140a4cd10();
void sub_140ad16a0(void (*)());
}
inline void *sub_140a4bd00::operator new(size_t) { return sub_140175460(0x68); }
void sub_140a4cbb0() {
    if (g_14180a109)
        return;
    g_14180a109 = true;
    sub_140ad1680() ? (void)0 : Finisher().sub_140ad1230(
        sub_140ad10f0(3, g_141158430, 0x23).sub_140ad1360(
            "CHECK failed: ::google::protobuf::internal::IsStartupProtobufLibraryStarted(): "));
    !sub_140ad1670() ? (void)0 : Finisher().sub_140ad1230(
        sub_140ad10f0(3, g_141158430, 0x24).sub_140ad1360(g_141089a30));
    sub_140ad19e0(0x1e9bf0, 0x1e9bf0, g_141158430);
    g_14180a0f0 = new sub_140a4bd00;
    sub_140ad16a0(sub_140a4cd10);
}

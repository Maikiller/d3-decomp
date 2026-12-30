struct sub_1402ae450 { char data[0x40]; ~sub_1402ae450(); };
struct sub_140ad10f0 : sub_1402ae450 {
    sub_140ad10f0(int, const char *, int);
    sub_140ad10f0 &sub_140ad1360(const char *);
    sub_140ad10f0 &operator<<(const char *s) { return sub_140ad1360(s); }
};
struct LogFinisher { void sub_140ad1230(sub_140ad10f0 &); };
extern "C" char g_1411696d0[], g_141169760[], g_141169790[], g_1411697c8[], g_141169800[];
extern "C" void sub_140b19660(char *p, int count) {
    int &last = *(int *)(p+0x1c);
    last > 0 ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_1411696d0, 0x89) << g_141169760 << g_141169790);
    count <= last ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_1411696d0, 0x8b).sub_140ad1360(g_1411697c8));
    count >= 0 ? (void)0 : LogFinisher().sub_140ad1230(
        sub_140ad10f0(3, g_1411696d0, 0x8c).sub_140ad1360(g_141169800));
    *(int *)(p+0x18) -= count;
    last = 0;
}

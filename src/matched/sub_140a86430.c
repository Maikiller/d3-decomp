struct Info {
    unsigned size, major, minor, build, platform;
    wchar_t csd[128];
    unsigned short spMajor, spMinor, suite;
    unsigned char type, reserved;
};
extern unsigned __int64 (*g_140fc1690)(unsigned __int64, unsigned, unsigned char);
extern int (*g_140fc15c8)(Info *, unsigned, unsigned __int64);
int sub_140a86430(unsigned ver, unsigned short sp)
{
    Info info = { sizeof(info), 0, 0, 0, 0, { 0 }, 0, 0 };
    unsigned __int64 const mask = g_140fc1690(g_140fc1690(g_140fc1690(0, 2, 1), 1, 1), 0x20, 1);
    info.major = (unsigned char)(ver >> 8);
    info.minor = (unsigned char)ver;
    info.spMajor = sp;
    return g_140fc15c8(&info, 0x23, mask) != 0;
}

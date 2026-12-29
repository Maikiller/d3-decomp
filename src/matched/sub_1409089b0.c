struct String { char d[0x20]; String(char *, unsigned __int64); String(const String &); String(String &&); ~String(); };
void sub_14017b820(String *, char *, unsigned __int64);
inline String::String(char *data, unsigned __int64 len) { sub_14017b820(this, data, len); }
struct Stream {
    __forceinline void sync() { char *p = (char *)this; unsigned __int64 used = *(char **)(p + 0x40) - *(char **)(p + 0x38);
        if (used > *(unsigned __int64 *)(p + 0x58)) { (*(char **)(p + 0x50))[used] = 0; *(unsigned __int64 *)(p + 0x58) = used; } }
    __forceinline String str() { String result(*(char **)((char *)this + 0x50), *(unsigned __int64 *)((char *)this + 0x58)); return result; }
    String sub_1409089b0();
};
String Stream::sub_1409089b0() { sync(); return str(); }

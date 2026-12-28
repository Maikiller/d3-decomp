extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
struct String { char data[0x18]; ~String(); };
extern "C" {
int sub_140701fe0(int);
String sub_140701160(int, const char *);
const char *sub_14017dce0(const String &);
void sub_140742d90(char *, int);
extern char g_140fe5bf0[];
void sub_14080b280(void *, char *out) {
    strcpy(out, sub_14017dce0(sub_140701160(sub_140701fe0(0x2e9), g_140fe5bf0)));
    sub_140742d90(out, 0x15);
}
}

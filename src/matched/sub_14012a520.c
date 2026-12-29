#include <string.h>
extern char sub_140127ef0(char *, int);
void sub_14012a520(void **p) {
    char buf[0x101];
    if (!sub_140127ef0(buf, 0x101))
        strcpy(buf, "<unknown>");
    (*(void (**)(void *, const char *, const char *, char *))((char *)*p + 0x8))(p, "%-10s%s", "User:", buf);
}

#include <string.h>
extern char sub_1401279c0(char *, int);
void sub_14012a160(void **p) {
    char buf[0x10];
    if (!sub_1401279c0(buf, 0x10))
        strcpy(buf, "<unknown>");
    (*(void (**)(void *, const char *, const char *, char *))((char *)*p + 0x8))(p, "%-10s%s", "Computer:", buf);
}

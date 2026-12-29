typedef char *(*Get)(void *, int, int);
typedef void (*Run)(void *, int, int);
void sub_140b27230(char *p, int x, int y) {
    char *obj = *(char **)(p + 0x108);
    char *q = (*(Get *)(*(char **)(obj) + 0x110))(obj, x, y);
    (*(Run *)(*(char **)(q) + 0x10))(q, x, y);
}

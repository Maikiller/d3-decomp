typedef struct { unsigned size; char *window; unsigned flags, count, timeout; } Info;
extern char *g_1416f15c8;
extern int (*g_140fc1da0)(Info *);
int sub_1406e52f0(void) {
    Info info;
    info.window = g_1416f15c8;
    info.flags = 0x2;
    info.count = 0x1;
    info.timeout = 0;
    info.size = 0x20;
    return g_140fc1da0(&info);
}

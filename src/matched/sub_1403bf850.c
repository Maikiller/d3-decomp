extern char g_140fc6ead[];
extern void sub_1401fb550(void *, int, float);
extern void sub_1403c0d50(void *, int);
typedef void (*Set)(void *, void *, int);
void sub_1403bf850(void *p) {
    (*(Set *)(*(char **)(p) + 0x120))(p, g_140fc6ead, 0);
    sub_1401fb550(p, 0, 0.0f);
    sub_1403c0d50(p, 0);
}

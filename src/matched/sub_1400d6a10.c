typedef struct { char fields[0xc0]; } Field;
extern void *g_1413e02c0, *g_141403720, *g_1413e0380;
typedef struct { Field parent, field; } Descriptor;
extern Descriptor g_1417ac2f0;
extern char sub_140fc6ead, g_1417ac470;
extern void sub_1401895e0(void *, const char *, void *, int, __int64, int);
extern Field *sub_140189770(Field *, const char *, void *, int, int, int);

void sub_1400d6a10(void)
{
    Field field;
    sub_1401895e0(&g_1417ac2f0, &sub_140fc6ead, g_1413e02c0, 8, 0, 0);
    g_1417ac2f0.field = *sub_140189770(&field, &sub_140fc6ead, g_141403720, 0, 0x21, 8);
    sub_1401895e0(&g_1417ac470, 0, g_1413e0380, 0x10, 0, 0);
}

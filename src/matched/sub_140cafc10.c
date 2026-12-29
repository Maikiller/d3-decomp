typedef struct {
    int type;
    char name[0x10], unit[0x10];
    const char *description;
    float minValue, maxValue, initial;
    int scale, points;
    char mappingData[0x18];
    int mapping;
    void *values;
} Param;
extern Param g_14181fa40, g_14181faa0;
extern void *g_14181fb00, *g_141415bd0[];
extern int g_14181fb18, g_14181fb10;
extern char g_141196548[], g_141196554[], g_141196560[], g_1411965a8[], g_140fc6ead[], g_1411965b8[];
extern void sub_140ca6c30(char *, char *, int);
#include <string.h>
void **sub_140cafc10(void) {
    memset((char *)&g_14181fa40 + 4, 0, 0x5c);
    g_14181fa40.type = 0;
    sub_140ca6c30(g_14181fa40.name, g_141196548, 0x10);
    sub_140ca6c30(g_14181fa40.unit, g_141196554, 0x10);
    g_14181fa40.minValue = 10.0f;
    g_14181fa40.maxValue = 22000.0f;
    g_14181fa40.description = g_141196560;
    g_14181fa40.initial = 5000.0f;
    g_14181fa40.points = 1;
    memset((char *)&g_14181faa0 + 4, 0, 0x5c);
    g_14181faa0.type = 0;
    sub_140ca6c30(g_14181faa0.name, g_1411965a8, 0x10);
    sub_140ca6c30(g_14181faa0.unit, g_140fc6ead, 0x10);
    g_14181faa0.description = g_1411965b8;
    g_14181faa0.minValue = 1.0f;
    g_14181faa0.maxValue = 10.0f;
    g_14181faa0.initial = 1.0f;
    g_14181faa0.points = 1;
    g_14181fb00 = g_141415bd0;
    g_14181fb18 = 5;
    g_14181fb10 = 0x440;
    return &g_14181fb00;
}

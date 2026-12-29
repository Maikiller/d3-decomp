#include <string.h>
extern "C" void sub_140ca6c30(char *, const char *, int);
struct Desc {
    int type;
    char name[0x10];
    char label[0x10];
    const char *description;
    float min, max, def;
    int pad;
    int mapping;
    char rest[0x1c];
};
struct Info { void *desc; char pad[8]; int size; int pad2; int count; };
extern "C" Desc g_14181ee20;
extern "C" Info g_14181ee80;
extern "C" char g_141415640[];
extern "C" Info *sub_140ca9570()
{
    memset(&g_14181ee20, 0, sizeof(Desc));
    g_14181ee20.type = 0;
    sub_140ca6c30(g_14181ee20.name, "Level", 0x10);
    sub_140ca6c30(g_14181ee20.label, "", 0x10);
    g_14181ee20.description = "Distortion value.  0.0 to 1.0.  Default = 0.5.";
    g_14181ee20.min = 0;
    g_14181ee20.max = 1.0f;
    g_14181ee20.def = 0.5f;
    g_14181ee20.mapping = 0x1;
    g_14181ee80.desc = g_141415640;
    g_14181ee80.count = 0x9;
    g_14181ee80.size = 0x220;
    return &g_14181ee80;
}

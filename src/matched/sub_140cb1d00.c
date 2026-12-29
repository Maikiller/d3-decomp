#include <string.h>
#pragma intrinsic(memset)
extern "C" void sub_140ca6c30(char *, const char *, int);
extern "C" char g_141196554[];
struct Param {
    int type; char name[16]; char label[16]; const char *description;
    float min, max, def; int pad0; int mapping; int rest[7];
};
struct Desc { void *first; void *pad; int a; int pad1; int b; };
extern "C" Param g_14181fb40;
extern "C" Desc g_14181fba0;
extern "C" char g_141415cc0[];
extern "C" Desc *sub_140cb1d00(void)
{
    memset(g_14181fb40.name, 0, 0x5c);
    g_14181fb40.type = 0;
    sub_140ca6c30(g_14181fb40.name, "Cutoff freq", 16);
    sub_140ca6c30(g_14181fb40.label, "hz", 16);
    g_14181fb40.description = "Highpass cutoff frequency in hz.  10.0 to 22000.0.  Default = 1000.0";
    g_14181fb40.min = 10.0f;
    g_14181fb40.max = 22000.0f;
    g_14181fb40.def = 1000.0f;
    g_14181fb40.mapping = 1;
    g_14181fba0.first = g_141415cc0;
    g_14181fba0.b = 0x1a;
    g_14181fba0.a = 0x320;
    return &g_14181fba0;
}

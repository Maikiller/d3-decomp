#define I(p,n) (*(int *)((char *)(p) + (n)))
#include <string.h>
extern void sub_140ca6c30(char *,const char *,int);
extern int g_141821cf0, g_141821d50;
extern char g_141821cf4[], g_141821d54[], g_1414165b0[];
extern char * g_141821db0;
extern int g_141821dc8, g_141821dc0;
char **sub_140cc6f70(void) {
    memset(g_141821cf4,0,0x5c);
    g_141821cf0 = 0;
    sub_140ca6c30(g_141821cf4,"Cutoff freq",0x10);
    sub_140ca6c30(g_141821cf4+0x10,"hz",0x10);
    *(const char **)(g_141821cf4+0x24) = "Lowpass cutoff frequency in hz.   1.0 to output 22000.0.  Default = 5000.0.";
    I(g_141821cf4,0x2c) = 0x41200000;
    I(g_141821cf4,0x30) = 0x46abe000;
    I(g_141821cf4,0x34) = 0x459c4000;
    I(g_141821cf4,0x3c) = 1;
    memset(g_141821d54,0,0x5c);
    g_141821d50 = 0;
    sub_140ca6c30(g_141821d54,"Resonance",0x10);
    sub_140ca6c30(g_141821d54+0x10,"",0x10);
    *(const char **)(g_141821d54+0x24) = "Lowpass resonance Q value. 1.0 to 10.0.  Default = 1.0.";
    I(g_141821d54,0x2c) = 0x3f800000;
    I(g_141821d54,0x30) = 0x41200000;
    I(g_141821d54,0x34) = 0x3f800000;
    I(g_141821d54,0x3c) = 1;
    g_141821db0 = g_1414165b0;
    g_141821dc8 = 3;
    g_141821dc0 = 0x488;
    return &g_141821db0;
}

typedef unsigned char u8;
extern char g_1416dcc9e, g_1416dd9f0, g_1416dcea9;
extern void* g_1416dcc88;
extern int g_1416dd8c0;
extern char g_1416dcca0[];
extern void (*g_140fc14d8)(void*);
extern void (*g_1416dcc70)(void);
__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
void* sub_140db9800(void*);
void sub_14058fb90(void);
void sub_140db983c(void*, int, int, int);
void sub_140db9806(void*, void*);
void sub_14058db90(void);
void sub_14058ebb0(u8 c)
{
    if (g_1416dcc9e && !g_1416dd9f0) {
        void* h = sub_140db9800(g_1416dcc88);
        if (h) {
            int m = g_1416dd8c0;
            g_1416dd9f0 = 1;
            if (m == 2 && c) {
                EnterCriticalSection(g_1416dcca0);
                g_1416dcc70();
            }
            sub_14058fb90();
            if (g_1416dcea9) {
                sub_140db983c(h, 0x15, 4, 0);
                sub_140db983c(h, 0x11, 0, 0);
            }
            sub_140db9806(g_1416dcc88, h);
            sub_14058db90();
            g_1416dd9f0 = 0;
        }
    }
}

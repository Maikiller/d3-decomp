typedef void *HWND;
__declspec(dllimport) __int64 __stdcall SendMessageA(HWND, unsigned, unsigned __int64, __int64);
extern volatile unsigned int dword_1416dd9d0;
extern int dword_1416dd8c4;
extern void *qword_1416dcc88;
void sub_14058da70(void);
void sub_140590190(void);
void sub_140590560(int a);
HWND sub_140db97ee(void *a);
void sub_1405900f0(void)
{
    unsigned a = dword_1416dd9d0 & 0x3ff;
    unsigned short n;
    HWND h;
    sub_14058da70();
    sub_140590190();
    n = *(volatile unsigned short*)&dword_1416dd9d0;
    if (a != (n & 0x3ff))
        sub_140590560((n & 0x3ff) == 0x12 ? 3 : dword_1416dd8c4);
    h = sub_140db97ee(qword_1416dcc88);
    if (h) {
        SendMessageA(h, 0x283, 0x22, 0);
        SendMessageA(h, 0x283, 0x21, 0);
    }
}

extern unsigned char g_1416f5282;
typedef struct { char d[0x10]; } Buf;
void sub_1402623f0(void*, void*);
void sub_140775160(void*, void*, int, int);
void sub_140838120(void*, void*, int, void*, Buf*);
void sub_140262430(void*, void*, int, int, float, float);
void sub_1404e3fc0(char* t, char* o)
{
    if (g_1416f5282 & 1) {
        sub_1402623f0(o, t + 0x240);
    } else {
        void* h;
        Buf buf;
        sub_140775160(o, &h, 0, 0);
        sub_140838120(&h, o, 0, o + 8, &buf);
        sub_140262430(o, t + 0x240, 0, 9, 7.0f, 18.0f);
    }
}

typedef struct { int a, type; char d[0x128]; } S;
void sub_1408f8580(void*, void*, void*, S*);
void sub_1404ea5a0(void*, int*, int, int, int);
void sub_1404e81f0(void*, int*, int, int);
void sub_1408f8340(void* a, void* b, void* c, int d)
{
    S s;
    int color;
    if (d) {
        sub_1408f8580(a, b, c, &s);
        switch (s.type) {
        case 1:
            color = 0xff0000ff;
            sub_1404ea5a0((char*)&s + 0xa0, &color, 3, 0, 0);
            break;
        case 5:
            color = 0xff0000ff;
            sub_1404e81f0((char*)&s + 0xf4, &color, 3, 0);
            break;
        }
    }
}

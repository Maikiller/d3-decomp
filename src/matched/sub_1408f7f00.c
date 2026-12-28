typedef struct { int a, type; char d[0x128]; } S;
void sub_1408f8120(void*, void*, void*, S*);
void sub_1404ea5a0(void*, int*, int, int, int);
void sub_1404eb600(void*, int*, int, int);
void sub_1408f7f00(void* a, void* b, void* c, int d)
{
    S s;
    int color;
    if (d) {
        sub_1408f8120(a, b, c, &s);
        switch (s.type) {
        case 1:
            color = 0xff0000ff;
            sub_1404ea5a0((char*)&s + 0xa0, &color, 3, 0, 0);
            break;
        case 2:
            color = 0xff0000ff;
            sub_1404eb600((char*)&s + 0xc8, &color, 3, 0);
            break;
        }
    }
}

extern char* g_1416f5250;
extern int g_1413efe10, g_1413efe14;
int* sub_1401ba830(void*, int);
void sub_1403ac9b0(int);
int sub_1403be980(void*);
int sub_1403ac440(int, float, float, void*, int, int, int);
void sub_1403bf2c0(void*, int);
int sub_1403be5b0(char* o, int id, float x, float y, void* p, int q)
{
    int cur = *(int*)(o + 0xb38);
    if (cur != -1) {
        void* h = *(void**)(g_1416f5250 + 0xa20);
        if (h) {
            int* r;
            if (cur == g_1413efe10) cur = g_1413efe14;
            r = sub_1401ba830(h, cur);
            if (r) sub_1403ac9b0(*r);
        }
    }
    *(int*)(o + 0xb38) = -1;
    if (id != -1) {
        sub_1403bf2c0(o, sub_1403ac440(id, x, y, p, q, sub_1403be980(o), -1));
    }
    return *(int*)(o + 0xb38);
}

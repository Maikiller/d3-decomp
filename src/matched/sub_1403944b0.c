typedef struct { int f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24, f28, f2c, f30; } S;
void* sub_1401757a0(int, int, int, int);
void sub_1403944b0(void* t, S** out, int* ok)
{
    *ok = 1;
    *out = (S*)sub_1401757a0(0x34, 4, 0, 0);
    (*out)->f8 = 0;
    (*out)->fc = 0;
    (*out)->f10 = 0x400;
    (*out)->f14 = 0x300;
    (*out)->f20 = 0x400;
    (*out)->f24 = 0x300;
    (*out)->f20 = 0x400;
    (*out)->f24 = 0x300;
    (*out)->f2c = 0x20;
    (*out)->f30 = 0;
}

void* sub_14019f5f0(void);
int sub_140116020(void*);
int sub_140190720(int, int);
int sub_140382900(char* t)
{
    int v;
    if (*(int*)(t + 0x54) == 2) return 0;
    v = sub_140116020(sub_14019f5f0());
    switch (*(int*)(t + 0x498)) {
    case 0x8086:
    case 0x10de: if (v >= 4) return 4; return 3;
    case 0x1002:
        if (v >= 4) return 4;
        if (sub_140190720(0x1f, 2)) return 3;
        return (sub_140190720(0x20, 2) != 0) + 1;
    }
    return 0;
}

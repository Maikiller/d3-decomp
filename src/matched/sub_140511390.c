void sub_140171830(int, const char*, int, int);
__declspec(noreturn) void sub_140176250(int);
extern const char g_140fc6ead[];
void sub_140511390(char* o, int v)
{
    *(int*)(o + 0xf58) = v;
    switch (v) {
    case 0: *(int*)(o + 0x4d4) |= 7; break;
    case 1: *(int*)(o + 0x4d4) |= 0xb; break;
    case 2: *(int*)(o + 0x4d4) |= 0xe; break;
    case 3: *(int*)(o + 0x4d4) |= 0xd; break;
    case 4: *(int*)(o + 0x4d4) |= 3; break;
    case 5: *(int*)(o + 0x4d4) |= 6; break;
    case 6: *(int*)(o + 0x4d4) |= 9; break;
    case 7: *(int*)(o + 0x4d4) |= 0xc; *(int*)(o + 0xf58) = 3; break;
    default: sub_140171830(0, g_140fc6ead, 0x8a, 1); sub_140176250(1);
    }
}

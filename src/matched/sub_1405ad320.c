extern float g_1413f7a68;
void sub_14059bf00(void*, void*, float, float);
void sub_1405ad320(char* t, void* a, float f)
{
    float s;
    int i;
    if (*(int*)(t + 0x3080) == 3)
        s = 20.0f;
    else
        s = g_1413f7a68;
    for (i = 0; i < *(int*)(t + 0x306c); i++) {
        void* o = *(void**)(t + 0x80 + (__int64)i * 0xb0);
        if (o)
            sub_14059bf00(o, a, f, s);
    }
}

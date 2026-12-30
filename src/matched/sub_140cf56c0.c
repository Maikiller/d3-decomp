extern float g_140fea090, g_140fce4fc;
int sub_140cf56c0(char *p) {
    char *q = *(void **)(p + 0x320);
    (*(void (**)(void *, float))(*(char **)(p + 0x20) + 0xb0))(p + 0x20, *(int *)(q + 0x378) * g_140fea090 - g_140fce4fc);
    return 0;
}

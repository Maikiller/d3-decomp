extern char **g_1414720c8;
void sub_1401aa670(void) {
    if (g_1414720c8) {
        (*(void (**)(void *))(*g_1414720c8 + 0x18))(g_1414720c8);
        if (g_1414720c8) (*(void (**)(void *, int))*g_1414720c8)(g_1414720c8, 5);
        g_1414720c8 = 0;
    }
}

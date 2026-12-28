extern char g_140fc99c4[];
void sub_14017de10(void *, const char *, int);
void sub_140189060(char *p, int id) {
    *(int *)p = id;
    sub_14017de10(p + 0x8, g_140fc99c4, id);
    *(int *)(p + 0x20) = 1;
}

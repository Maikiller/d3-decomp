extern void sub_140124030(char *);
extern void (*g_140fc25b0)(void *,char *,__int64);
void sub_140123d60(void *p, int n) {
    char buffer[0x70];
    sub_140124030(buffer);
    g_140fc25b0(p, buffer + 0xd, n);
}

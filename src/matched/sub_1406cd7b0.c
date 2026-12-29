extern unsigned char sub_1406e9e10(void *);
extern void sub_1406cc790(void *);
void sub_1406cd7b0(char *p) {
    if (!*(void **)(p + 0x28) && sub_1406e9e10(p + 0x30)) return;
    sub_1406cc790(p);
}

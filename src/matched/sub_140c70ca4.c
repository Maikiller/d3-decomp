extern __declspec(dllimport) void sub_140fc1980(void *);
extern void sub_140c743ec(void *);
void sub_140c70ca4(char *p) {
    sub_140fc1980(p + 0x28);
    if (*(void **)(p + 0x50)) {
        sub_140c743ec(*(void **)(p + 0x50));
        *(void **)(p + 0x50) = 0;
    }
    *(int *)(p + 0x58) = 0;
    *(int *)(p + 0x5c) = 0;
}

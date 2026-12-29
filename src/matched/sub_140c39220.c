extern void (*sub_140fc2538)(char *);
extern void (*g_141414840)(char *);
void sub_140c39220(char *p) {
    if (*(char * *)(p + 0x40)) {
        sub_140fc2538(*(char * *)(p + 0x40));
        *(char * *)(p + 0x40) = 0;
    }
    g_141414840(*(char * *)(p + 0x18));
    *(char * *)(p + 0x18) = 0;
}

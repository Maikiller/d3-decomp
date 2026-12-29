extern unsigned sub_1406ebd00(void *);
unsigned sub_1404a3170(char *p) {
    unsigned now = sub_1406ebd00(p);
    unsigned start = *(unsigned *)(p + 0x158);
    if (!start) return 0;
    return start <= now ? now - start : 0;
}

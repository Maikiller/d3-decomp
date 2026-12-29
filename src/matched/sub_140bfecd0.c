extern "C" char g_140fc6ead[];
extern "C" int sub_140c014d0(void *, unsigned, void *, unsigned *, void *, unsigned);
extern "C" const char *sub_140be2690(int);
extern "C" void sub_140c1ad60(const char *, int, const char *, int, const char *, ...);
extern "C" int sub_140bfecd0(char *p, unsigned index, void *data, unsigned size) {
    unsigned written = 0;
    int error = sub_140c014d0(p + 0x98, index, p + 0x1b0 + index * 0x78ULL, &written, data, size);
    if (error) {
        sub_140c1ad60("casc", 4, g_140fc6ead, 0, "Failed to flush table with deletes '%u'. Error (%u): %s",
                index, error, sub_140be2690(error));
        return error;
    }
    ((unsigned *)(*(char **)(p + 0x48) + 0x110))[index] = written;
    return 0;
}

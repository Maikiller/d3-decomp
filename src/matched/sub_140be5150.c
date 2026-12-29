extern "C" void sub_140be39d0(char *, void *);
extern "C" const char *sub_140be2690(int);
extern "C" void sub_140c1ad60(const char *, int, const char *, int, const char *, const char *, int, const char *);
extern "C" void sub_140be5150(void *key, int err) {
    char buf[0x28];
    sub_140be39d0(buf, key);
    sub_140c1ad60("casc", 4, "", 0, "Failed to update data residency for handle key '%s'. Error (%u): %s", buf, err, sub_140be2690(err));
}

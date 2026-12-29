int sub_140175420(int), sub_140841e10(char*);
int sub_14051d640(char *p) {
    return sub_140841e10(p) ^ sub_140175420(*(int*)(p+0x10)) ^ sub_140175420(*(int*)(p+0x14));
}

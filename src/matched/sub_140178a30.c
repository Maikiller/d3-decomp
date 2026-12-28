int sub_140178a30(char c, const char *set) {
    for (; *set; ++set) if (c == *set) return 1;
    return 0;
}

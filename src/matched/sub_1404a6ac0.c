extern int sub_140189aa0(const char*);
extern int sub_1404a6a50(void *, int);

int sub_1404a6ac0(void *p, const char *s) {
    if (s && *s)
        return sub_1404a6a50(p, sub_140189aa0(s));
    return -1;
}

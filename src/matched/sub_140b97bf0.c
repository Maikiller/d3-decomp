struct Key { __int64 data[2]; };
struct Range { void *ptr; int len; };
extern int sub_140be6f60(void *, struct Key *, struct Range *, void *, int);
extern void sub_140b7a2a0(char *, struct Key *);
extern char *sub_140be2690(int);
extern int sub_140b98010(int);
extern char g_141170230, g_140fc6ead, g_141172fa0;
extern void sub_140c1ad60(char *, int, char *, int, char *, char *, int, char *);
int sub_140b97bf0(char *ctx, struct Key *key, void *out, void *buf, int size) {
    struct Key copy = *key;
    struct Range range = {buf, size};
    int rc = sub_140be6f60(*(void * *)(ctx + 0x38), &copy, &range, out, 1);
    if (rc) {
        char text[0x28];
        sub_140b7a2a0(text, key);
        sub_140c1ad60(&g_141170230, 4, &g_140fc6ead, 0, &g_141172fa0, text, rc, sub_140be2690(rc));
    }
    return sub_140b98010(rc);
}

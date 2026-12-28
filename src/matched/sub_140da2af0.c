extern int g_1411d2d28[];
extern char __ImageBase_1411d2720[];
int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
void sub_140da2af0(const char *name, int v, int *out, int *seen)
{
    unsigned int i;
    for (i = 0; i < 10; i++) {
        const char *s = __ImageBase_1411d2720 + g_1411d2d28[i];
        if (!strcmp(s, name)) {
            if (!seen[i]) { seen[i] = 1; out[i] = v; }
            return;
        }
    }
}

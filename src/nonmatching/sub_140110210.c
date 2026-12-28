extern char defsep(void);
extern int slen(const char *s);
void f(char *s, int cap, char sep) {
    int len, i; char c;
    if (s) {
        if (!sep) sep = defsep();
        if (cap >= 2) {
            len = slen(s);
            i = len - 1;
            c = len > 0 ? s[i] : 0;
            if (c != sep) {
                if (c == '/' || c == '\\') len = i;
                i = cap - 2;
                if (len <= i) i = len;
                s[i] = sep;
                s[i + 1] = 0;
            }
        }
    }
}

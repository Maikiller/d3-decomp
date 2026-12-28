extern char label[];
extern bool sub_14011f0f0(char *);
extern void sub_14011a6c0(int, char *, int);
void f(char *a) {
    if (a[0] && a[1] && !sub_14011f0f0(a+2)) sub_14011a6c0(0, label, 1);
}

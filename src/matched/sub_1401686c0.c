typedef int (*Callback)(void *);
extern Callback *sub_14016ab30(void);
int f(void *a) {
    if (*sub_14016ab30()) return (*sub_14016ab30())(a);
    return 0;
}

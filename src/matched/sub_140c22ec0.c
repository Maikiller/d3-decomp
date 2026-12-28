extern unsigned (*g_140fc1918)(void);
extern int (*g_140fc1cc0)(unsigned, void (*)(void), void *);
void sub_140c22ef0(void);
int sub_140c22ec0(void) {
    return g_140fc1cc0(g_140fc1918(), sub_140c22ef0, 0);
}

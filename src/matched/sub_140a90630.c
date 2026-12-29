extern "C" int (*g_140fc2680)(void *, void *);
extern "C" void *sub_140a90630(void *p, void *q) {
    return !g_140fc2680(q, p) ? q : 0;
}

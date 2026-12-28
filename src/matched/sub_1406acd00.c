void sub_1406ac990(void *);
void cleanup(void *);

extern "C" void sub_1406acd00(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406ac990(p);
}

void sub_1406ac8b0(void *);
void cleanup(void *);

extern "C" void sub_1406acce0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406ac8b0(p);
}

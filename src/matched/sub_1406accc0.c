void sub_1406ac810(void *);
void cleanup(void *);

extern "C" void sub_1406accc0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406ac810(p);
}

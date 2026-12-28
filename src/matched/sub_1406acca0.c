void sub_1406ac770(void *);
void cleanup(void *);

extern "C" void sub_1406acca0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406ac770(p);
}

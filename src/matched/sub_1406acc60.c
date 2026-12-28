void sub_1406ac5f0(void *);
void cleanup(void *);

extern "C" void sub_1406acc60(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406ac5f0(p);
}

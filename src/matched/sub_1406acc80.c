void sub_1406ac6d0(void *);
void cleanup(void *);

extern "C" void sub_1406acc80(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406ac6d0(p);
}

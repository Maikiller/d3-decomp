void sub_1406dc0f0(void *);
void cleanup(void *);

extern "C" void sub_1406dc0d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406dc0f0(p);
}

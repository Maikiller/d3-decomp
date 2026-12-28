void sub_1406508e0(void *);
void cleanup(void *);

extern "C" void sub_1406508a0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1406508e0(p);
}

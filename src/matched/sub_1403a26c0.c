void sub_1403a26e0(void *);
void cleanup(void *);

extern "C" void sub_1403a26c0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1403a26e0(p);
}

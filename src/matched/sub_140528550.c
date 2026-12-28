void sub_1405281a0(void *);
void cleanup(void *);

extern "C" void sub_140528550(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405281a0(p);
}

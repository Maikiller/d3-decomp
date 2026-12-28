void sub_1402d9e50(void *);
void cleanup(void *);

extern "C" void sub_1402d9e30(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1402d9e50(p);
}

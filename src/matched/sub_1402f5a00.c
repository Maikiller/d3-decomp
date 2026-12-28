void sub_1402f5a90(void *);
void cleanup(void *);

extern "C" void sub_1402f5a00(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1402f5a90(p);
}

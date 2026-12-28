void sub_1402f5a20(void *);
void cleanup(void *);

extern "C" void sub_1402f59e0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1402f5a20(p);
}

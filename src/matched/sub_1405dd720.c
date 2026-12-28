void sub_1405dd6a0(void *);
void cleanup(void *);

extern "C" void sub_1405dd720(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1405dd6a0(p);
}

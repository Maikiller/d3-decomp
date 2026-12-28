void sub_1402d9db0(void *);
void cleanup(void *);

extern "C" void sub_1402d9d70(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1402d9db0(p);
}

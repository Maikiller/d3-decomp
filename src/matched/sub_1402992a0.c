void sub_1402991b0(void *);
void cleanup(void *);

extern "C" void sub_1402992a0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1402991b0(p);
}

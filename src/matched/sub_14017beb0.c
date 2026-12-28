void sub_14017bed0(void *);
void cleanup(void *);

extern "C" void sub_14017beb0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14017bed0(p);
}

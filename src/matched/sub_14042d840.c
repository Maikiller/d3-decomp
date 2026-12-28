void sub_14042d860(void *);
void cleanup(void *);

extern "C" void sub_14042d840(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_14042d860(p);
}

void sub_140a61b30(void *);
void cleanup(void *);

extern "C" void sub_140a619b0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140a61b30(p);
}

void sub_1407ec2a0(void *);
void cleanup(void *);

extern "C" void sub_1407ec3a0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_1407ec2a0(p);
}

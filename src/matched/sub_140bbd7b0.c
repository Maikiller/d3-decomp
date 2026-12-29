void *sub_140bbd6c0(void *);
bool sub_140bbdb20(void *, char **, char *, void *);

bool sub_140bbd7b0(void *p, char **pos, char *end, void *ctx)
{
    while (*pos < end) {
        void *entry = sub_140bbd6c0(ctx);
        if (!sub_140bbdb20(p, pos, end, entry))
            return false;
    }
    return true;
}

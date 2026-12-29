void *sub_140bbd680(void *);
bool sub_140bbda00(void *, char **, char *, void *);

bool sub_140bbd740(void *p, char **pos, char *end, void *ctx)
{
    while (*pos < end) {
        void *entry = sub_140bbd680(ctx);
        if (!sub_140bbda00(p, pos, end, entry))
            return false;
    }
    return true;
}

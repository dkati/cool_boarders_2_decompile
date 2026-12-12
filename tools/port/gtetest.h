typedef struct {
    const char *name, *sig;
    void (*orig)(CPU *), (*ours)(CPU *);
} Test;
extern const Test tests[];
extern const int test_count;

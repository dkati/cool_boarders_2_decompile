typedef struct {
    const char *name, *sig;
    void (*orig)(CPU *), (*ours)(CPU *);
} Test;
extern const Test tests[];
extern const int test_count;
typedef struct {
    u32 addr;
    void (*fn)(CPU *);
} Drawer;
extern const Drawer drawers[];
extern const int drawer_count;

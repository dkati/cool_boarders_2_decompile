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
/* instructions of the original code that the game itself no longer needs */
void rt_syscall(CPU *c, u32 pc);
u32 rt_cop0_read(CPU *c, int reg);
void rt_cop0_write(CPU *c, int reg, u32 v);
void rt_bad_insn(CPU *c, u32 pc, u32 word);

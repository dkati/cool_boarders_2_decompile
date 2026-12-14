/* port/runtime.c for vartest.c, without its main */
#define main rt_main
#include "../../port/runtime.c"
void t_install(void) { SetUnhandledExceptionFilter(on_crash); AddVectoredExceptionHandler(1, on_guest_jump); }
void t_host(void (*f)(void)) { alloc_host_stack(); run_on_host_stack(f); }

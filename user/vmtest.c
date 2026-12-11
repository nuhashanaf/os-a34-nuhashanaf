#include "kernel/types.h"
#include "kernel/vmstat.h"
#include "user/user.h"

void
show(char *label)
{
  struct vmstat st;

  if(vmstat(&st) < 0){
    printf("vmstat failed\n");
    exit(1);
  }

  printf("%s\n", label);
  printf("sz: %lu\n", st.sz);
  printf("resident: %lu\n", st.resident);
  printf("lazy: %lu\n", st.lazy);
  printf("ptpages: %lu\n", st.ptpages);
  printf("freepages: %lu\n\n", st.freepages);
}

int
main(void)
{
  show("Before allocation");

  char *p = sbrklazy(3 * 4096);

  if(p == (char *)-1){
    printf("Allocation failed\n");
    exit(1);
  }

  show("After lazy allocation");

  p[0] = 1;
  show("After touching first page");

  p[4096] = 2;
  show("After touching second page");

  p[8192] = 3;
  show("After touching third page");

  sbrk(-3 * 4096);
  show("After freeing pages");

  exit(0);
}

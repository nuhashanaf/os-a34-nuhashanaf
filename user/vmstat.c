#include "kernel/types.h"
#include "kernel/vmstat.h"
#include "user/user.h"

int
main(void)
{
  struct vmstat st;

  if(vmstat(&st) < 0){
    printf("vmstat failed\n");
    exit(1);
  }

  printf("sz: %lu\n", st.sz);
  printf("resident: %lu\n", st.resident);
  printf("lazy: %lu\n", st.lazy);
  printf("ptpages: %lu\n", st.ptpages);
  printf("freepages: %lu\n", st.freepages);

  exit(0);
}

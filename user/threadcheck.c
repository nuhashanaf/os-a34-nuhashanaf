#include "kernel/types.h"
#include "user/user.h"
#include "user/uthread.h"

static int ran = 0;
static int total = 0;
static int failures = 0;

void
check(char *name, int ok)
{
  printf("%s: %s\n", name, ok ? "PASS" : "FAIL");
  if(!ok)
    failures++;
}

void
worker(void *arg)
{
  ran++;
  total += (int)(uint64)arg;
}

int
main(void)
{
  thread_init();

  check("Main thread ID", thread_self() == 0);

  thread_yield();
  check("Yield without workers", thread_self() == 0);

  check("Join self", thread_join(0) == -1);
  check("Join negative ID", thread_join(-1) == -1);
  check("Join invalid ID", thread_join(8) == -1);
  check("Join unused slot", thread_join(1) == -1);

  int ids[7];

  for(int i = 0; i < 7; i++){
    ids[i] = thread_create(worker, (void *)(uint64)(i + 1));
    check("Thread ID assignment", ids[i] == i + 1);
  }

  check("No premature execution", ran == 0);
  check("Thread capacity", thread_create(worker, 0) == -1);

  thread_yield();

  check("All seven workers ran", ran == 7);
  check("Argument passing", total == 28);
  check("Exited slots not reused early",
        thread_create(worker, 0) == -1);

  for(int i = 0; i < 7; i++)
    check("Join completed thread", thread_join(ids[i]) == 0);

  check("Repeated join", thread_join(1) == -1);

  int id = thread_create(worker, (void *)10);
  check("Slot reuse", id == 1);

  check("Join waits for worker", thread_join(id) == 0);
  check("Reused thread executed", ran == 8 && total == 38);

  if(failures == 0)
    printf("ALL EDGE TESTS PASSED\n");
  else
    printf("FAILED TESTS: %d\n", failures);

  exit(failures != 0);
}

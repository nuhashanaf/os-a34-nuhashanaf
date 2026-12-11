#include "kernel/types.h"
#include "user/user.h"
#include "user/uthread.h"

static struct mutex lock;
static int counter = 0;

void
worker(void *arg)
{
  int id = thread_self();

  for(int i = 0; i < 5; i++){
    mutex_lock(&lock);

    int temp = counter;
    thread_yield();
    counter = temp + 1;

    printf("Thread %d: counter = %d\n", id, counter);

    mutex_unlock(&lock);
    thread_yield();
  }
}

int
main(void)
{
  thread_init();
  lock.locked = 0;

  int a = thread_create(worker, 0);
  int b = thread_create(worker, 0);
  int c = thread_create(worker, 0);

  printf("Created threads: %d %d %d\n", a, b, c);

  thread_join(a);
  thread_join(b);
  thread_join(c);

  printf("Final counter: %d\n", counter);

  if(counter == 15)
    printf("TEST PASSED\n");
  else
    printf("TEST FAILED\n");

  exit(0);
}

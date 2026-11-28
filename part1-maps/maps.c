#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int global_initialized = 42;
int global_uninitialized;

static void print_maps(void) {
  FILE *f = fopen("/proc/self/maps", "r");
  if (f == NULL) {
    perror("fopen /proc/self/maps");
    exit(1);
  }
  char line[512];
  while (fgets(line, sizeof line, f) != NULL)
    fputs(line, stdout);
  fclose(f);
}

static void nested(void) {
  int local_in_nested = 2;
  printf("local_in_nested     = %p\n", (void *)&local_in_nested);
}

int main(void) {
  int local = 1;
  const char *literal = "string literal";
  char *small = malloc(100);
  char *big = malloc(4 * 1024 * 1024);
  if (small == NULL || big == NULL) {
    perror("malloc");
    free(small);
    free(big);
    return 1;
  }

  printf("pid                 = %d\n", getpid());
  printf("main (code)         = %p\n", (void *)main);
  printf("global_initialized  = %p\n", (void *)&global_initialized);

  printf("global_uninitialized = %p\n", (void *)&global_uninitialized);
  printf("literal             = %p\n", (void *)literal);
  printf("local               = %p\n", (void *)&local);
  printf("small               = %p\n", (void *)small);
  printf("big                 = %p\n", (void *)big);

  printf("\n--- /proc/self/maps ---\n");
  print_maps();

  /* Зіставлення адрес наведено в answers.md. */
  nested();

  free(small);
  free(big);
  return 0;
}

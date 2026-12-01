#include <stdio.h>
#include "tests.h"

int tests_run;

int main(void)
{
  test_format();
  test_text();
  test_layout();
  test_focus();
  printf("host tests: %d passed\n", tests_run);
  return 0;
}

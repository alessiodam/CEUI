#ifndef TESTS_H
#define TESTS_H

#include "internal.h"

#define RUN(test) (test(), tests_run++)

extern int tests_run;

ui__box_t *fake_frame(void);
void test_format(void);
void test_text(void);
void test_layout(void);
void test_focus(void);

#endif

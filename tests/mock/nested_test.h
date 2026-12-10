#ifndef INCLUDED_NESTED_TEST_H
#define INCLUDED_NESTED_TEST_H

#ifdef __cplusplus
extern "C"
{
#endif

  /* Runs test_function as a test in a nested runner, so a C test can check
   * the outcome of a test that is supposed to fail. If crash_on_fail is
   * non-zero the nested run crashes on a failure. A crash is recorded instead
   * of taking down the process. Replaces the results of any earlier run. */
  void nested_test_run(void (*test_function)(void), int crash_on_fail);

  /* Frees the nested runner. Call it from the group teardown. */
  void nested_test_release(void);

  unsigned int nested_test_failure_count(void);
  unsigned int nested_test_check_count(void);
  int nested_test_has_crashed(void);
  int nested_test_output_contains(const char* text);

#ifdef __cplusplus
}
#endif

#endif /* INCLUDED_NESTED_TEST_H */

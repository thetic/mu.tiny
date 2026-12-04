#ifndef INCLUDED_CFIXTURE_H
#define INCLUDED_CFIXTURE_H

#ifdef __cplusplus
extern "C"
{
#endif

  struct MutinyCFixtureResult
  {
    unsigned int failure_count;
    unsigned int property_count;
    char property_name[64];
    char property_value[64];
    char output[1024];
  };

  /**
   * Run @p test as an isolated test and report what it did, so a C test can
   * assert on failures and properties without a C++ fixture.
   */
  void mutiny_c_fixture_run(
      void (*test)(void),
      struct MutinyCFixtureResult* result
  );

#ifdef __cplusplus
}
#endif

#endif /* INCLUDED_CFIXTURE_H */

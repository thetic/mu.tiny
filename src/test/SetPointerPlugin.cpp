#include "mu/tiny/test/SetPointerPlugin.hpp"

#include "mu/tiny/test/Shell.hpp"

#include "mu/tiny/String.hpp"

namespace mu {
namespace tiny {
namespace test {

namespace {

// One node per saved pointer, newest first, so nothing is reserved while no
// test uses MUTINY_PTR_SET.
struct MutinySavedPointer
{
  void** orig;
  void* orig_value;
  MutinySavedPointer* next;
};

MutinySavedPointer* saved_pointers = nullptr;
size_t saved_count = 0;

void forget_saved_pointers()
{
  while (saved_pointers != nullptr) {
    MutinySavedPointer* next = saved_pointers->next;
    delete saved_pointers;
    saved_pointers = next;
  }
  saved_count = 0;
}

} // namespace

SetPointerPlugin::SetPointerPlugin()
  : Plugin("SetPointerPlugin")
{
  forget_saved_pointers();
}

void SetPointerPlugin::store(void** function)
{
  if (saved_count >= SetPointerPlugin::max_set) {
    FAIL_TEST("Maximum number of function pointers installed!");
  }
  saved_pointers =
      new MutinySavedPointer{ function, *function, saved_pointers };
  saved_count++;
}

void SetPointerPlugin::post_test_action(Shell& /*test*/, Result& /*result*/)
{
  for (const MutinySavedPointer* saved = saved_pointers; saved != nullptr;
       saved = saved->next) {
    *saved->orig = saved->orig_value;
  }
  forget_saved_pointers();
}

} // namespace test
} // namespace tiny
} // namespace mu

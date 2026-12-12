#include "mu/tiny/test/jump_buffer.hpp"

#include "mu/tiny/features.hpp"
#include "mu/tiny/test.hpp"

TEST_GROUP(test::jump_buffer)
{};

namespace {

void count_call(void* data)
{
  ++*static_cast<int*>(data);
}

struct Nesting
{
  int remaining;
  int reached;
};

void nest(void* data)
{
  auto* nesting = static_cast<Nesting*>(data);
  nesting->reached++;
  if (--nesting->remaining > 0) {
    mu::tiny::test::set_jump(nest, nesting);
  }
}

void jump_out(void* /*data*/)
{
  mu::tiny::test::long_jump();
}

void jump_out_of_the_inner_call(void* data)
{
  auto* inner_returned = static_cast<bool*>(data);
  *inner_returned = mu::tiny::test::set_jump(jump_out, nullptr);
}

#if MUTINY_HAVE_EXCEPTIONS
void throw_it(void* /*data*/)
{
  // NOLINTNEXTLINE(bugprone-std-exception-baseclass)
  throw mu::tiny::test::FailedException();
}
#endif

} // namespace

TEST(test::jump_buffer, RunsTheFunctionAndReturnsTrue)
{
  int calls = 0;

  CHECK(mu::tiny::test::set_jump(count_call, &calls));

  CHECK_EQUAL(1, calls);
}

TEST(test::jump_buffer, NestsDeeperThanAnyFixedBufferWouldAllow)
{
  Nesting nesting = { 60, 0 };

  CHECK(mu::tiny::test::set_jump(nest, &nesting));

  CHECK_EQUAL(60, nesting.reached);
}

TEST(test::jump_buffer, LongJumpReturnsFalseFromTheInnermostSetJump)
{
  CHECK(!mu::tiny::test::set_jump(jump_out, nullptr));
}

TEST(test::jump_buffer, LongJumpLeavesTheEnclosingSetJumpRunning)
{
  bool inner_returned = true;

  CHECK(mu::tiny::test::set_jump(jump_out_of_the_inner_call, &inner_returned));

  CHECK(!inner_returned);
}

TEST(test::jump_buffer, SetJumpWorksAgainAfterALongJump)
{
  int calls = 0;
  CHECK(!mu::tiny::test::set_jump(jump_out, nullptr));

  CHECK(mu::tiny::test::set_jump(count_call, &calls));
  CHECK(!mu::tiny::test::set_jump(jump_out, nullptr));

  CHECK_EQUAL(1, calls);
}

#if MUTINY_HAVE_EXCEPTIONS
TEST(test::jump_buffer, SetJumpWorksAgainAfterAnExceptionLeavesIt)
{
  bool caught = false;
  try {
    mu::tiny::test::set_jump(throw_it, nullptr);
  } catch (const mu::tiny::test::FailedException&) {
    caught = true;
  }
  CHECK(caught);

  CHECK(!mu::tiny::test::set_jump(jump_out, nullptr));
}
#endif

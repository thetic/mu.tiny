#include "mu/tiny/test/jump_buffer.hpp"

#include <setjmp.h>

namespace mu {
namespace tiny {
namespace test {

namespace {

// Each set_jump() keeps its jump buffer in its own stack frame and chains it to
// the one before, so the static footprint is one pointer however deeply the
// test phases nest.
struct MutinyJumpFrame
{
  jmp_buf buffer;
  MutinyJumpFrame* previous;
};

MutinyJumpFrame* innermost_frame = nullptr;

// Puts back the enclosing frame however set_jump() is left: normally, through
// longjmp(), or by an exception unwinding through it.
class FrameGuard
{
public:
  explicit FrameGuard(MutinyJumpFrame& frame) noexcept
    : previous_(innermost_frame)
  {
    frame.previous = previous_;
  }
  ~FrameGuard() { innermost_frame = previous_; }
  FrameGuard(const FrameGuard&) = delete;
  FrameGuard& operator=(const FrameGuard&) = delete;

private:
  MutinyJumpFrame* previous_;
};

} // namespace

bool set_jump(void (*function)(void*), void* data)
{
  // Locals that live across setjmp must be volatile, or some compilers
  // (avr-gcc) warn that longjmp might clobber the arguments.
  void (*volatile const callback)(void*) = function;
  void* volatile const argument = data;
  MutinyJumpFrame frame;
  const FrameGuard guard(frame);
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4611)
#endif
  if (0 == setjmp(frame.buffer)) {
#ifdef _MSC_VER
#pragma warning(pop)
#endif
    innermost_frame = &frame;
    callback(argument);
    return true;
  }
  return false;
}

void long_jump(void)
{
  MutinyJumpFrame* frame = innermost_frame;
  innermost_frame = frame->previous;
  longjmp(frame->buffer, 1);
}

} // namespace test
} // namespace tiny
} // namespace mu

#include "mu/tiny/test/Failure.hpp"

#include "mu/tiny/test/Shell.hpp"

#include "mu/tiny/RomString.hpp"
#include "mu/tiny/String.hpp"

namespace mu {
namespace tiny {
namespace test {

Failure::Failure(
    Shell* test,
    const char* file_name,
    int_least32_t line_number,
    const String& the_message
)
  : test_name_(test->get_formatted_name())
  , test_name_only_(test->get_name())
  , file_name_(file_name)
  , line_number_(line_number)
  , test_file_name_(test->get_file())
  , test_line_number_(test->get_line_number())
  , message_(the_message)
{
}

Failure::Failure(Shell* test, const String& the_message)
  : test_name_(test->get_formatted_name())
  , test_name_only_(test->get_name())
  , file_name_(test->get_file())
  , line_number_(test->get_line_number())
  , test_file_name_(test->get_file())
  , test_line_number_(test->get_line_number())
  , message_(the_message)
{
}

Failure::Failure(Shell* test, const char* file_name, int_least32_t line_num)
  : test_name_(test->get_formatted_name())
  , test_name_only_(test->get_name())
  , file_name_(file_name)
  , line_number_(line_num)
  , test_file_name_(test->get_file())
  , test_line_number_(test->get_line_number())
  , message_("no message")
{
}

Failure::Failure(Failure&& other) noexcept
  : test_name_(static_cast<String&&>(other.test_name_))
  , test_name_only_(static_cast<String&&>(other.test_name_only_))
  , file_name_(static_cast<String&&>(other.file_name_))
  , line_number_(other.line_number_)
  , test_file_name_(static_cast<String&&>(other.test_file_name_))
  , test_line_number_(other.test_line_number_)
  , message_(static_cast<String&&>(other.message_))
{
}

const String& Failure::get_file_name() const
{
  return file_name_;
}

const String& Failure::get_test_file_name() const
{
  return test_file_name_;
}

const String& Failure::get_test_name() const
{
  return test_name_;
}

const String& Failure::get_test_name_only() const
{
  return test_name_only_;
}

int_least32_t Failure::get_failure_line_number() const
{
  return line_number_;
}

int_least32_t Failure::get_test_line_number() const
{
  return test_line_number_;
}

const String& Failure::get_message() const
{
  return message_;
}

bool Failure::is_outside_test_file() const
{
  return test_file_name_ != file_name_;
}

bool Failure::is_in_helper_function() const
{
  return line_number_ < test_line_number_;
}

String Failure::create_but_was_string(
    const String& expected,
    const String& actual
)
{
  return string_from_format(
      "expected <%s>\n\tbut was  <%s>", expected.c_str(), actual.c_str()
  );
}

String Failure::create_difference_at_pos_string(
    const String& actual,
    size_t offset,
    size_t reported_position
)
{
  String result;
  const size_t extra_characters_window = 20;
  const size_t half_of_extra_characters_window = extra_characters_window / 2;

  String padding_for_preventing_out_of_bounds(
      half_of_extra_characters_window, ' '
  );
  String actual_string = padding_for_preventing_out_of_bounds + actual +
                         padding_for_preventing_out_of_bounds;
  String different_string = string_from_format(
      MUTINY_ROM_CSTR("difference starts at position %lu at: <"),
      static_cast<unsigned long>(reported_position)
  );

  result += "\n";
  result += string_from_format(
      "\t%s%s>\n",
      different_string.c_str(),
      actual_string.substr(offset, extra_characters_window).c_str()
  );

  result += string_from_format(
      "\t%s^",
      String(different_string.size() + half_of_extra_characters_window, ' ')
          .c_str()
  );
  return result;
}

String Failure::create_user_text(const String& text)
{
  String user_message = "";
  if (!text.empty()) {
    user_message += "Message: ";
    user_message += text;
    user_message += "\n\t";
  }
  return user_message;
}

} // namespace test
} // namespace tiny
} // namespace mu

#include "mu/tiny/test/JUnitOutputPlugin.hpp"

#include "mu/tiny/test/JUnitOutput.hpp"

#include "mu/tiny/StringView.hpp"
#include "mu/tiny/help_text.hpp" // IWYU pragma: keep

#include <stddef.h>

namespace mu {
namespace tiny {
namespace test {

JUnitOutputPlugin::JUnitOutputPlugin(const String& default_package_name)
  : Plugin("JUnitOutputPlugin")
  , default_package_name_(default_package_name)
{
}

bool JUnitOutputPlugin::parse_arguments(int /*argc*/, const char* const* argv)
{
  String arg = argv[0];
  constexpr char file_flag[] = "-pjunit-file=";
  constexpr size_t file_flag_len = sizeof(file_flag) - 1;
  if (string_starts_with(arg, file_flag)) {
    if (arg.size() == file_flag_len) {
      return false;
    }
    file_name_ = arg.substr(file_flag_len);
    active_ = true;
    return true;
  }

  constexpr char flag[] = "-pjunit";
  constexpr size_t flag_len = sizeof(flag) / sizeof(flag[0]);

  if (!string_starts_with(arg, flag)) {
    return false;
  }
  if (arg.size() > (flag_len - 1)) {
    if (arg[flag_len - 1] != '=') {
      return false;
    }
    package_name_ = arg.substr(flag_len);
    package_set_ = true;
  } else {
    package_name_ = "";
    package_set_ = false;
  }
  active_ = true;
  return true;
}

String JUnitOutputPlugin::get_help() const
{
#if MUTINY_HELP_TEXT
  return "  -pjunit[=<name>]  - output JUnit XML as <name>.xml\n"
         "                      (defaults to the executable basename)\n"
         "  -pjunit-file=<name>\n"
         "                    - write the XML to <name>.xml; <name> from\n"
         "                      -pjunit still prefixes the class names\n";
#else
  return "";
#endif
}

Output* JUnitOutputPlugin::create_output()
{
  if (!active_) {
    return nullptr;
  }
  auto* output = new JUnitOutput;
  const String& package = package_set_ ? package_name_ : default_package_name_;
  if (!package.empty()) {
    output->set_package_name(package);
  }
  if (!file_name_.empty()) {
    output->set_file_name(file_name_);
  }
  return output;
}

} // namespace test
} // namespace tiny
} // namespace mu

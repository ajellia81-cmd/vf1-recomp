// Offline host-menu translations; no game ROM text or network UI is changed.
#pragma once
#include <string>
#include <string_view>
namespace vf_menu {
void set_language(std::string_view saved_code, std::string_view system_code);
const char *language_code();
std::string text(std::string_view english);
std::string choice_name(std::string_view saved_code);
const char *step(std::string_view saved_code, int direction);
} // namespace vf_menu

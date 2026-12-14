#include "../../src/host/menu_locale.h"
#include <cassert>
#include <string_view>
int main()
{
    using namespace vf_menu;
    set_language("auto", "ko-KR");
    assert(std::string_view(language_code()) == "ko");
    assert(text("Resume") == "게임으로 돌아가기");
    assert(text("Smooth motion") == "스무드 모션");
    assert(text("Show FPS") == "FPS 표시");
    assert(text("Pad buttons") == "버튼 설정");
    assert(text("Menu language") == "메뉴 언어");
    assert(text("Resolution") == "해상도");
    assert(text("Vibration strength") == "진동 강도");
    assert(text("Vibration players") == "진동 대상");
    assert(text("Shows the frame rate inside the screen safe area.").find("프레임") != std::string::npos);
    assert(text("Any pad: Backbone One Pro").find("Backbone One Pro") != std::string::npos);
    assert(text("Press a pad button for Punch (player 1). View or Esc keeps it; Delete clears it.").find("펀치") != std::string::npos);
    assert(text("Coin") == "코인" && text("Menu") == "메뉴");
    assert(std::string_view(step("en", 1)) == "ko");
    assert(std::string_view(step("ko", -1)) == "en");
    set_language("en", "ko-KR");
    assert(text("Resume") == "Resume");
    set_language("auto", "zh-Hant-TW");
    assert(std::string_view(language_code()) == "zh-Hant");
    set_language("ja", "ko-KR");
    assert(text("Resume") != "Resume");
    return 0;
}

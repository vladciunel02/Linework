#include "ColorHelper.h"
#include <sstream>
#include <iomanip>

 std::string colorToHex(const Color& color) {
        std::ostringstream oss;
        oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(color.getR())
            << std::setw(2) << std::setfill('0') << static_cast<int>(color.getG())
            << std::setw(2) << std::setfill('0') << static_cast<int>(color.getB());
        return "#" + oss.str();
    }
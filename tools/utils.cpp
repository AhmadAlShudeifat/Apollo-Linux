#include "utils.h"
#include <boost/locale/encoding_utf.hpp>

std::wstring from_utf8(const std::string_view& string) {
    if (string.empty()) return {};
    return boost::locale::conv::utf_to_utf<wchar_t>(
        string.begin(), string.end(), boost::locale::conv::stop);
}

std::string to_utf8(const std::wstring_view& string) {
    if (string.empty()) return {};
    return boost::locale::conv::utf_to_utf<char>(
        string.begin(), string.end(), boost::locale::conv::stop);
}

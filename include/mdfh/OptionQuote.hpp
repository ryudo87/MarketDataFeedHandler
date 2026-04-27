#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace mdfh {

struct OptionQuote {
    std::string symbol;
    std::string expiry;
    double strike = 0.0;
    char optionType = 'C';
    double bid = 0.0;
    double ask = 0.0;
    double last = 0.0;
    std::int64_t timestampNs = 0;

    static std::optional<OptionQuote> fromCsv(std::string_view line);
    std::string toString() const;
};

} // namespace mdfh

#include "mdfh/OptionQuote.hpp"

#include <array>
#include <charconv>
#include <sstream>
#include <string>

namespace mdfh {
namespace {

bool parseDouble(const std::string& token, double& out) {
    const char* begin = token.data();
    const char* end = token.data() + token.size();
    auto [ptr, ec] = std::from_chars(begin, end, out);
    return ec == std::errc{} && ptr == end;
}

bool parseInt64(const std::string& token, std::int64_t& out) {
    const char* begin = token.data();
    const char* end = token.data() + token.size();
    auto [ptr, ec] = std::from_chars(begin, end, out);
    return ec == std::errc{} && ptr == end;
}

} // namespace

std::optional<OptionQuote> OptionQuote::fromCsv(std::string_view line) {
    std::array<std::string, 8> fields;
    std::size_t fieldIndex = 0;

    std::string token;
    std::stringstream stream{std::string(line)};
    while (std::getline(stream, token, ',')) {
        if (fieldIndex >= fields.size()) {
            return std::nullopt;
        }
        fields[fieldIndex++] = token;
    }

    if (fieldIndex != fields.size()) {
        return std::nullopt;
    }

    OptionQuote quote;
    quote.symbol = fields[0];
    quote.expiry = fields[1];

    if (!parseDouble(fields[2], quote.strike)) {
        return std::nullopt;
    }

    if (fields[3].size() != 1 || (fields[3][0] != 'C' && fields[3][0] != 'P')) {
        return std::nullopt;
    }
    quote.optionType = fields[3][0];

    if (!parseDouble(fields[4], quote.bid) || !parseDouble(fields[5], quote.ask) || !parseDouble(fields[6], quote.last)) {
        return std::nullopt;
    }

    if (!parseInt64(fields[7], quote.timestampNs)) {
        return std::nullopt;
    }

    return quote;
}

std::string OptionQuote::toString() const {
    std::ostringstream out;
    out << symbol << ' ' << expiry << ' ' << strike << optionType
        << " bid=" << bid
        << " ask=" << ask
        << " last=" << last
        << " ts=" << timestampNs;
    return out.str();
}

} // namespace mdfh

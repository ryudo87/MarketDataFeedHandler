#include "mdfh/ConsolePublisher.hpp"

#include <iostream>

namespace mdfh {

void ConsolePublisher::publish(const OptionQuote& quote) {
    std::cout << "[QUOTE] " << quote.toString() << '\n';
}

} // namespace mdfh

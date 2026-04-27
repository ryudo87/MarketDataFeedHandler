#pragma once

#include "mdfh/FeedHandler.hpp"

namespace mdfh {

class ConsolePublisher final : public MarketDataPublisher {
public:
    void publish(const OptionQuote& quote) override;
};

} // namespace mdfh

#pragma once

#include "mdfh/OptionQuote.hpp"

#include <atomic>
#include <memory>
#include <string_view>

namespace mdfh {

class MarketDataPublisher {
public:
    virtual ~MarketDataPublisher() = default;
    virtual void publish(const OptionQuote& quote) = 0;
};

class FeedHandler {
public:
    explicit FeedHandler(std::shared_ptr<MarketDataPublisher> publisher);

    bool onRawMessage(std::string_view rawMessage);

    std::uint64_t processedCount() const noexcept;
    std::uint64_t rejectedCount() const noexcept;

private:
    std::shared_ptr<MarketDataPublisher> publisher_;
    std::atomic<std::uint64_t> processedCount_{0};
    std::atomic<std::uint64_t> rejectedCount_{0};
};

} // namespace mdfh

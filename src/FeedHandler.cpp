#include "mdfh/FeedHandler.hpp"

#include <stdexcept>

namespace mdfh {

FeedHandler::FeedHandler(std::shared_ptr<MarketDataPublisher> publisher)
    : publisher_(std::move(publisher)) {
    if (!publisher_) {
        throw std::invalid_argument("publisher must not be null");
    }
}

bool FeedHandler::onRawMessage(std::string_view rawMessage) {
    auto quote = OptionQuote::fromCsv(rawMessage);
    if (!quote.has_value()) {
        ++rejectedCount_;
        return false;
    }

    publisher_->publish(*quote);
    ++processedCount_;
    return true;
}

std::uint64_t FeedHandler::processedCount() const noexcept {
    return processedCount_.load();
}

std::uint64_t FeedHandler::rejectedCount() const noexcept {
    return rejectedCount_.load();
}

} // namespace mdfh

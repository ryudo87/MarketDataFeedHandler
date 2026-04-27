
#include "mdfh/ConsolePublisher.hpp"
#include "mdfh/FeedHandler.hpp"

#include <iostream>
#include <memory>
#include <string_view>
#include <vector>

int main() {
    auto publisher = std::make_shared<mdfh::ConsolePublisher>();
    mdfh::FeedHandler handler(publisher);

    const std::vector<std::string_view> sampleFeed{
        "AAPL,2026-06-19,210.0,C,4.1,4.2,4.15,1712751000123456789",
        "TSLA,2026-06-19,180.0,P,6.8,7.0,6.9,1712751001123456789",
        "INVALID,LINE"
    };

    for (const auto line : sampleFeed) {
        const bool accepted = handler.onRawMessage(line);
        std::cout << "raw='" << line << "' status=" << (accepted ? "accepted" : "rejected") << '\n';
    }

    std::cout << "processed=" << handler.processedCount()
              << " rejected=" << handler.rejectedCount() << '\n';

    return 0;
}

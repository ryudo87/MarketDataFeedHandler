#include "mdfh/FeedHandler.hpp"

#include <cstdlib>
#include <iostream>
#include <memory>
#include <vector>

namespace {

class CapturingPublisher final : public mdfh::MarketDataPublisher {
public:
    void publish(const mdfh::OptionQuote& quote) override {
        quotes.push_back(quote);
    }

    std::vector<mdfh::OptionQuote> quotes;
};

int assertTrue(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "Assertion failed: " << message << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

} // namespace

int main() {
    auto publisher = std::make_shared<CapturingPublisher>();
    mdfh::FeedHandler handler(publisher);

    const bool accepted = handler.onRawMessage("AAPL,2026-06-19,210.0,C,4.1,4.2,4.15,1712751000123456789");
    const bool rejected = handler.onRawMessage("BROKEN_LINE");

    if (assertTrue(accepted, "valid line should be accepted") != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }

    if (assertTrue(!rejected, "invalid line should be rejected") != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }

    if (assertTrue(handler.processedCount() == 1, "processed count should be 1") != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }

    if (assertTrue(handler.rejectedCount() == 1, "rejected count should be 1") != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }

    if (assertTrue(publisher->quotes.size() == 1, "publisher should receive exactly one quote") != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }

    if (assertTrue(publisher->quotes.front().symbol == "AAPL", "symbol should parse as AAPL") != EXIT_SUCCESS) {
        return EXIT_FAILURE;
    }

    std::cout << "All tests passed\n";
    return EXIT_SUCCESS;
}

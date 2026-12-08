// Typed events with priorities and cancellation.
#include <iostream>

#include "minsa/api/Minsa.h"

namespace ev = minsa::event;

struct ChatMessage : ev::Cancellable {
    std::string text;
};

int main() {
    // Runs first (lower priority value) and cancels messages that contain "spam".
    auto filter = ev::subscribe<ChatMessage>(
        [](ChatMessage& message) {
            if (message.text.find("spam") != std::string::npos) message.cancel();
        },
        {.priority = ev::EventPriority::High}
    );

    auto printer =
        ev::subscribe<ChatMessage>([](ChatMessage& message) { std::cout << "chat: " << message.text << '\n'; });

    ChatMessage hello{.text = "hello"};
    ChatMessage spam{.text = "buy spam now"};
    ev::emit(hello); // printed
    ev::emit(spam);  // cancelled by the filter, the printer never sees it
    std::cout << "spam cancelled: " << std::boolalpha << spam.isCancelled() << '\n';
    return 0;
}

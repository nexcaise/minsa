// Loggers with levels and several sinks.
#include <iostream>

#include "minsa/api/Minsa.h"

int main() {
    minsa::io::Logger logger("Example");
    logger.setLevel(minsa::io::LogLevel::Debug);
    logger.addSink(std::make_shared<minsa::io::FileSink>("example.log"));

    logger.info("Minsa {}", minsa::version().toString());
    logger.debug("hooked {} functions", 3);
    logger.warn("signature {:#x} not found", 0xBEEF);
    logger.trace("below the Debug threshold, dropped");

    logger.flush();
    std::cout << "log also written to example.log\n";
    return 0;
}

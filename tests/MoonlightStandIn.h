#pragma once

#include <cstdint>
#include <string>

// Does what the Moonlight app does to be paired, which takes until someone types a PIN. Gives whether it is then.
[[nodiscard]] bool askToPair(std::uint16_t port, const std::string& shownPin);

#pragma once

#include <cstdint>
#include <string>

#include <moonlight/Host.h>

// Does what the Moonlight app does to be paired, which takes until someone types a PIN. Gives whether it is then.
[[nodiscard]] bool askToPair(std::uint16_t port, const std::string& shownPin);
// The answer to something like "/applist", asked by that phone or another one, encrypted and showing who it is
std::string askAsPhone(std::uint16_t port, const std::string& target, bool isOther = false);
// What a computer keeps that this phone is paired with by that name, and the other one as well
moonlight::Kept makeKeptWithPhone(const std::string& name);

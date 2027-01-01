#pragma once

#include <filesystem>

namespace lholo::settings {

// The data directory belongs to the game instance, outside the install ZIP.
std::filesystem::path dataDirectory(std::filesystem::path const& modDir);

// Returns the imported folder name, or an empty path for a new/existing profile.
// Throws before settings are loaded if an import cannot be completed safely.
std::filesystem::path prepareUserData(std::filesystem::path const& modDir);

} // namespace lholo::settings

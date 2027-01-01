#include "settings/UserData.h"
#include "settings/SettingsStore.h"
#include "structure/StructurePaths.h"

#include <Windows.h>
#include <fstream>
#include <stdexcept>
#include <nlohmann/json.hpp>

namespace lholo::settings {
namespace fs = std::filesystem;
namespace {

fs::path modPath(fs::path const& dir) {
    auto path = fs::absolute(dir).lexically_normal();
    if (!path.has_filename()) path = path.parent_path();
    if (_wcsicmp(path.parent_path().filename().c_str(), L"mods") != 0) throw std::runtime_error("Expected an instance mods folder");
    return path;
}

// Sync libraries may contain several nested UUIDs. Use extended paths for
// the copy only, so stored schematic paths stay compatible with the UI.
fs::path extended(fs::path path) {
    auto const& name = path.make_preferred().native();
    if (name.starts_with(LR"(\\?\)")) return path;
    if (name.starts_with(LR"(\\)")) return LR"(\\?\UNC\)" + name.substr(2);
    return LR"(\\?\)" + name;
}

// Never follow a junction or symbolic link from another mod's data tree.
bool present(fs::path const& path) {
    auto flags = GetFileAttributesW(path.c_str());
    if (flags == INVALID_FILE_ATTRIBUTES) {
        auto error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) return false;
        throw fs::filesystem_error("Cannot inspect user data", path, std::error_code(error, std::system_category()));
    }
    if (flags & FILE_ATTRIBUTE_REPARSE_POINT) throw std::runtime_error("Linked user data cannot be imported");
    return true;
}

bool hasData(fs::path const& dir) {
    if (!present(dir)) return false;
    auto cfg = dir / "config";
    if (present(cfg) && (present(cfg / "config.json") || present(cfg / "placements")
                         || present(cfg / "client_only_grab.enabled"))) return true;
    auto library = dir / "schematics";
    return present(library) && !fs::is_empty(library);
}

void copyTree(fs::path const& from, fs::path const& to, bool placements = false) {
    if (!present(from)) return;
    for (auto const& entry : fs::directory_iterator(from)) {
        auto const& path = entry.path();
        if (!present(path)) throw std::runtime_error("Source changed during import");
        auto target = to / path.filename();
        if (entry.is_directory()) {
            fs::create_directory(target);
            copyTree(path, target, placements);
        } else if (entry.is_regular_file() && (!placements || path.extension() == ".json")) {
            fs::copy_file(path, target);
        }
    }
}

void copySettings(fs::path const& from, fs::path const& stage, fs::path const& dest) {
    auto src = from / "config" / "config.json";
    if (!present(src)) return;
    Settings checked;
    if (!loadSettingsFile(src, checked)) throw std::runtime_error("Cannot read old settings");
    std::ifstream input(src, std::ios::binary);
    auto json = nlohmann::json::parse(input, nullptr, true, true);
    for (auto key : {"lastStructurePath", "savedStructurePath"}) {
        auto field = json.find(key);
        if (field == json.end() || !field->is_string() || field->get_ref<std::string const&>().empty()) continue;
        auto path = structure::detail::pathFromUtf8(field->get<std::string>());
        if (path.is_relative()) path = from.parent_path().parent_path() / path;
        auto relative = path.lexically_normal().lexically_relative(from / "schematics");
        if (relative.empty() || *relative.begin() == "..") continue;
        if (fs::is_regular_file(extended(stage / "schematics" / relative)))
            *field = structure::detail::pathToUtf8(dest / "schematics" / relative);
    }
    std::ofstream output;
    output.exceptions(std::ios::failbit | std::ios::badbit);
    output.open(stage / "config" / "config.json", std::ios::binary);
    output << json.dump(2);
    output.close();
}

} // namespace

fs::path dataDirectory(fs::path const& dir) {
    return modPath(dir).parent_path().parent_path() / "AltematicaData";
}

fs::path prepareUserData(fs::path const& dir) {
    auto mod = modPath(dir);
    auto dest = dataDirectory(mod);
    auto mods = mod.parent_path();
    for (auto name : {"Altematica", "AltematicaUpgrade", "LHolo"}) {
        auto sibling = mods / name;
        if (sibling != mod && present(sibling) && present(sibling / "manifest.json")
            && !present(sibling / "manifest.json.close"))
            throw std::runtime_error("Disable the other Altematica or LHolo in LeviLauncher first");
    }
    if (present(dest)) {
        if (!fs::is_directory(dest)) throw std::runtime_error("Invalid AltematicaData directory");
        return {};
    }
    fs::path source;
    for (auto const& candidate : {mod, mods / "Altematica", mods / "LHolo"}) {
        if (candidate != mod && (!present(candidate) || !present(candidate / "manifest.json.close"))) continue;
        if (hasData(candidate)) {
            source = candidate;
            break;
        }
    }
    if (mod.filename() == "AltematicaUpgrade" && source.empty())
        throw std::runtime_error("Disable the old Altematica or LHolo in LeviLauncher before upgrading");

    // Publish only a complete profile. A failed import leaves the old mod intact
    // and the next launch can retry without merging partial files or defaults.
    auto stage = dest.parent_path() / ("AltematicaData.tmp-" + std::to_string(GetCurrentProcessId())
                                     + "-" + std::to_string(GetTickCount64()));
    if (!fs::create_directory(stage)) throw std::runtime_error("Cannot stage user data");
    try {
        fs::create_directories(stage / "config" / "placements");
        fs::create_directory(stage / "schematics");
        if (!source.empty()) {
            copyTree(extended(source / "schematics"), extended(stage / "schematics"));
            if (present(source / "config")) {
                copyTree(extended(source / "config" / "placements"), extended(stage / "config" / "placements"), true);
                auto marker = source / "config" / "client_only_grab.enabled";
                if (present(marker)) fs::copy_file(marker, stage / "config" / marker.filename());
                copySettings(source, stage, dest);
            }
        }
        if (!MoveFileW(stage.c_str(), dest.c_str()))
            throw std::system_error(GetLastError(), std::system_category(), "Cannot publish user data");
    } catch (...) {
        std::error_code ignored;
        fs::remove_all(extended(stage), ignored);
        throw;
    }
    return source.filename();
}

} // namespace lholo::settings

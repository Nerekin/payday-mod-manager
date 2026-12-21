#include "ModManager.h"
#include <filesystem>
#include <iostream>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

constexpr std::string_view disabled_suffix = ".disabled";

ModManager::ModManager(const std::filesystem::path &directory)
    : m_directory(directory) {
  ensureModDirectoryExist();
  loadModsFromDirectory();
}

void ModManager::addMod(const Mod &mod) {
  std::filesystem::path target_directory = m_directory / mod.name;
  std::error_code ec;

  if (std::filesystem::create_directory(target_directory, ec)) {
    m_mods.push_back(mod);
    std::cout << "Mod is installed\n";
  } else if (ec) {
    std::cerr << "Error: Mod is not installed (" << ec.message() << ")\n";
  } else {
    std::cout << "Mod already exists\n";
  }
}

bool ModManager::toggleModStatus(const std::string &name) {
  for (Mod &mod : m_mods) {
    if (mod.name == name) {
      std::filesystem::path active_path = m_directory / mod.name;
      std::filesystem::path disabled_path = active_path;
      disabled_path += disabled_suffix;

      const auto &from_path = mod.installed ? active_path : disabled_path;
      const auto &to_path = mod.installed ? disabled_path : active_path;

      std::error_code ec;
      std::filesystem::rename(from_path, to_path, ec);

      if (ec) {
        std::cerr << "Error: Renaming failed (" << ec.message() << ")\n";
        return false;
      }

      mod.installed = !mod.installed;
      std::cout << "\nStatus is changed\n";
      return true;
    }
  }
  std::cerr << "\nError: Mod not found\n";
  return false;
}

void ModManager::findMod(const std::string &name) const {
  for (const Mod &mod : m_mods) {
    if (mod.name == name) {
      std::cout << mod.name << "  " << mod.version << "   "
                << (mod.installed ? "installed" : "not installed") << std::endl;
      return;
    }
  }
  std::cout << "\nMod not found\n";
}

void ModManager::showMods() const {
  if (m_mods.empty()) {
    std::cout << "\nNo mods installed\n";
  } else {
    std::cout << "\n--------Mods----------\n";
    for (const Mod &element : m_mods) {
      std::cout << element.name << "  " << element.version << "   "
                << (element.installed ? "installed" : "not installed")
                << std::endl;
    }
  }
}

void ModManager::ensureModDirectoryExist() {
  try {
    if (!std::filesystem::exists(m_directory) ||
        !std::filesystem::is_directory(m_directory)) {
      std::cout << "Creating mod directory...\n";
      std::filesystem::create_directory(m_directory);
    }
  } catch (const std::filesystem::filesystem_error &e) {
    std::cerr << "Error: failed to create mods directory: " << e.what() << '\n';
  }
}

void ModManager::loadModsFromDirectory() {
  try {
    for (const auto &entry : std::filesystem::directory_iterator(m_directory)) {
      if (entry.is_directory()) {
        std::string mod_name = entry.path().filename().string();
        if (mod_name.ends_with(disabled_suffix)) {
          mod_name.erase(mod_name.size() - disabled_suffix.size());
          m_mods.emplace_back(std::move(mod_name), "unknown", false);
        } else {
          m_mods.emplace_back(std::move(mod_name), "unknown", true);
        }
      }
    }
  } catch (const std::filesystem::filesystem_error &e) {
    std::cerr << "Error: failed reading: " << e.what() << '\n';
  }
}

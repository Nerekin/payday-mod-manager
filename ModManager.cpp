#include "ModManager.h"
#include <cstddef>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

ModManager::ModManager(const std::string &directory) : m_directory(directory) {
  ensureModDirectoryExist();
  loadModsFromDirectory();
}

void ModManager::addMod(const Mod &mod) { m_mods.push_back(mod); }

bool ModManager::toggleModStatus(const std::string &name) {
  for (Mod &mod : m_mods) {
    if (mod.name == name) {
      std::filesystem::path old_path = m_directory / mod.name;
      std::filesystem::path new_path = m_directory / (mod.name + ".disabled");
      std::error_code ec;

      if (!mod.installed) {
        std::filesystem::rename(old_path, new_path, ec);
        if (ec) {
          std::cerr << "Error: Renaming failed\n" << ec.message() << '\n';
          return false;
        }
      } else {
        std::filesystem::rename(new_path, old_path, ec);
        if (ec) {
          std::cerr << "Error: Renaming failed\n" << ec.message() << '\n';
          return false;
        }
      }
      mod.installed = !mod.installed;
      std::cout << "\nStatus is changed\n";
      return true;
    }
  }
  std::cout << "\nError: Mod not found\n";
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
        constexpr std::string_view disabled_suffix = ".disabled";
        if (mod_name.ends_with(".disabled")) {
          Mod mod{mod_name.erase(mod_name.size() - disabled_suffix.size()),
                  "unknown", false};
          m_mods.push_back(std::move(mod));
        } else {
          Mod mod{mod_name, "unknown", true};
          m_mods.push_back(std::move(mod));
        }
      }
    }
  } catch (const std::filesystem::filesystem_error &e) {
    std::cerr << "Error: failed reading: " << e.what() << '\n';
  }
}

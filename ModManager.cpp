#include "ModManager.h"
#include <filesystem>
#include <iostream>
#include <vector>

void addMod(std::vector<Mod> &mods, const Mod &new_mod) {
  mods.push_back(new_mod);
}

bool toggleModStatus(std::vector<Mod> &mods, const std::string &name) {
  for (Mod &mod : mods) {
    if (mod.name == name) {
      mod.installed = !mod.installed;
      std::cout << "\nStatus is changed\n";
      return true;
    }
  }
  std::cout << "\nMod not found\n";
  return false;
}

void findMod(const std::vector<Mod> &mods, const std::string &name) {
  for (const Mod &mod : mods) {
    if (mod.name == name) {
      std::cout << mod.name << "  " << mod.version << "   "
                << (mod.installed ? "installed" : "not installed") << std::endl;
      return;
    }
  }
  std::cout << "\nMod not found\n";
}

void showMods(const std::vector<Mod> &mods) {
  if (mods.empty()) {
    std::cout << "\nNo mods installed\n";
  } else {
    std::cout << "\n--------Mods----------\n";
    for (const Mod &element : mods) {
      std::cout << element.name << "  " << element.version << "   "
                << (element.installed ? "installed" : "not installed")
                << std::endl;
    }
  }
}

void ensureModDirectoryExist(const std::string &path) {
  try {
    if (!std::filesystem::exists(path) ||
        !std::filesystem::is_directory(path)) {
      std::cout << "Creating mod directory...\n";
      std::filesystem::create_directory(path);
    }
  } catch (std::filesystem::filesystem_error &e) {
    std::cerr << "Error: failed to create mods directory\n";
    e.what();
  }
}

void loadModsFromDirectory(std::vector<Mod> &mods, const std::string &path) {
  try {
    for (const auto &entry : std::filesystem::directory_iterator(path)) {
      std::filesystem::path mod_path = entry.path();
      if (std::filesystem::is_directory(mod_path)) {
        std::string mod_name = mod_path.filename().string();
        Mod mod{mod_name, "unkown", 1};
        mods.push_back(mod);
      }
    }
  } catch (std::filesystem::filesystem_error &e) {
    std::cerr << "Error: failed reading\n";
    e.what();
  }
}

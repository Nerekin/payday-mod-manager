#ifndef MODMANAGER_H
#define MODMANAGER_H

#include <filesystem>
#include <string>
#include <vector>

struct Mod {
  std::string name;
  std::string version;
  bool installed;
};

class ModManager {
private:
  std::vector<Mod> mods;
  std::filesystem::path path;

public:
  ModManager(const std::string &path);
};

void addMod(std::vector<Mod> &mods, const Mod &new_mod);
bool toggleModStatus(std::vector<Mod> &mods, const std::string &name);
void findMod(const std::vector<Mod> &mods, const std::string &name);
void showMods(const std::vector<Mod> &mods);
void ensureModDirectoryExist(const std::string &path);
void loadModsFromDirectory(std::vector<Mod> &mods, const std::string &path);

#endif

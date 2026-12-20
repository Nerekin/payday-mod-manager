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
  std::vector<Mod> m_mods;
  std::string m_directory;

  void ensureModDirectoryExist();

public:
  ModManager(const std::string &directory);

  void addMod(const Mod &mod);
  void showMods() const;
  bool toggleModStatus(const std::string &name);
  void findMod(const std::string &name);
  void loadModsFromDirectory();
};

void addMod(std::vector<Mod> &mods, const Mod &new_mod);
bool toggleModStatus(std::vector<Mod> &mods, const std::string &name);
void findMod(const std::vector<Mod> &mods, const std::string &name);
void showMods(const std::vector<Mod> &mods);
void ensureModDirectoryExist(const std::string &path);
void loadModsFromDirectory(std::vector<Mod> &mods, const std::string &path);

#endif

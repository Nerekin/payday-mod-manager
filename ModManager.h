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
  std::filesystem::path m_directory;

  void ensureModDirectoryExist();
  void loadModsFromDirectory();

public:
  explicit ModManager(const std::filesystem::path &directory);

  void addMod(const Mod &mod);
  void showMods() const;
  bool toggleModStatus(const std::string &name);
  void findMod(const std::string &name) const;
};

#endif

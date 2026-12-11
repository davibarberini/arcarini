#pragma once

#include <string>
#include <vector>

namespace arcarini {

enum class Action {
  Left,
  Right,
  Up,
  Down,
  Confirm,
  Back,
  Start,
  Scan,
  Trust,
  TabPrev,
  TabNext
};

enum class Screen { Home, Settings, Password };

enum class SettingsTab { Controllers, Wifi, Volume, System };

enum class CommandType {
  Launch,
  BluetoothScan,
  BluetoothPair,
  BluetoothTrust,
  BluetoothConnect,
  BluetoothDisconnect,
  WifiScan,
  WifiConnect,
  WifiDisconnect,
  SetVolume,
  ToggleMenuSounds,
  Reboot,
  PowerOff,
  Quit
};

struct Command {
  CommandType type = CommandType::Launch;
  int index = -1;
  std::string text;
  std::string extra;
  int value = 0;
};

struct ListItemInfo {
  bool paired = false;
  bool connected = false;
  bool trusted = false;
  bool secured = false;
  bool inUse = false;
};

struct FrameContext {
  int gameCount = 0;
  int listCount = 0;
  std::vector<ListItemInfo> items;
  std::vector<std::string> labels;
  bool allowQuit = true;
  bool busy = false;
};

enum class KeyKind { Char, Backspace, Ok };

struct KeyCap {
  KeyKind kind = KeyKind::Char;
  char ch = ' ';
};

class UiState {
 public:
  bool handle(Action action, const FrameContext& context);
  std::vector<Command> takeCommands();
  void clampLists(int gameCount, int listCount);

  void setVolume(int volume);
  void setMenuSounds(bool enabled);
  void show(Screen screen, SettingsTab tab, int listIndex = 0);
  bool selectGame(int index);
  bool clickTab(SettingsTab tab);
  bool clickRow(int index, const FrameContext& context);
  bool clickKey(int row, int col);

  Screen screen() const { return screen_; }
  SettingsTab tab() const { return tab_; }
  int gameIndex() const { return gameIndex_; }
  int listIndex() const { return listIndex_; }
  int volume() const { return volume_; }
  bool menuSounds() const { return menuSounds_; }
  bool powerArmed() const { return powerArmed_; }
  const std::string& password() const { return password_; }
  const std::string& pendingSsid() const { return pendingSsid_; }
  int keyRow() const { return keyRow_; }
  int keyCol() const { return keyCol_; }

  static KeyCap keyAt(int row, int col);

 private:
  bool handleHome(Action action, const FrameContext& context);
  bool handleSettings(Action action, const FrameContext& context);
  bool handlePassword(Action action);
  bool nudgeVolume(int delta);
  bool confirmSettings(const FrameContext& context);

  Screen screen_ = Screen::Home;
  SettingsTab tab_ = SettingsTab::Controllers;
  int gameIndex_ = 0;
  int listIndex_ = 0;
  int volume_ = 70;
  bool menuSounds_ = true;
  bool powerArmed_ = false;
  int keyRow_ = 0;
  int keyCol_ = 0;
  int passwordIndex_ = -1;
  std::string password_;
  std::string pendingSsid_;
  std::vector<Command> commands_;
};

const char* settingsTabLabel(SettingsTab tab);

}  // namespace arcarini

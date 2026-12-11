#include "ui/UiState.hpp"

#include <algorithm>

namespace arcarini {
namespace {

constexpr const char* kKeyRows[] = {
    "ABCDEFGHIJ",
    "KLMNOPQRST",
    "UVWXYZ0123",
    "456789.-_ ",
};

}  // namespace

const char* settingsTabLabel(SettingsTab tab) {
  switch (tab) {
    case SettingsTab::Controllers:
      return "CONTROLES";
    case SettingsTab::Wifi:
      return "WIFI";
    case SettingsTab::Volume:
      return "VOLUME";
    case SettingsTab::System:
      return "SISTEMA";
  }
  return "";
}

KeyCap UiState::keyAt(int row, int col) {
  if (row >= 0 && row < 4 && col >= 0 && col < 10) {
    return {KeyKind::Char, kKeyRows[row][col]};
  }
  if (row == 4 && col <= 0) return {KeyKind::Backspace, '\0'};
  if (row == 4) return {KeyKind::Ok, '\0'};
  return {KeyKind::Char, ' '};
}

bool UiState::handle(Action action, const FrameContext& context) {
  if (context.busy) return false;
  if (screen_ == Screen::Password) return handlePassword(action);
  if (screen_ == Screen::Settings) return handleSettings(action, context);
  return handleHome(action, context);
}

std::vector<Command> UiState::takeCommands() {
  std::vector<Command> out;
  out.swap(commands_);
  return out;
}

void UiState::clampLists(int gameCount, int listCount) {
  if (gameCount <= 0) gameIndex_ = 0;
  else gameIndex_ = std::clamp(gameIndex_, 0, gameCount - 1);
  if (listCount <= 0) listIndex_ = 0;
  else listIndex_ = std::clamp(listIndex_, 0, listCount - 1);
}

void UiState::setVolume(int volume) { volume_ = std::clamp(volume, 0, 100); }

void UiState::setMenuSounds(bool enabled) { menuSounds_ = enabled; }

void UiState::show(Screen screen, SettingsTab tab, int listIndex) {
  screen_ = screen;
  tab_ = tab;
  listIndex_ = listIndex;
  powerArmed_ = false;
}

bool UiState::selectGame(int index) {
  if (screen_ != Screen::Home || index < 0 || index == gameIndex_) return false;
  gameIndex_ = index;
  return true;
}

bool UiState::clickTab(SettingsTab tab) {
  if (screen_ != Screen::Settings || tab_ == tab) return false;
  tab_ = tab;
  listIndex_ = 0;
  powerArmed_ = false;
  return true;
}

bool UiState::clickRow(int index, const FrameContext& context) {
  if (screen_ != Screen::Settings || index < 0) return false;
  if (index != listIndex_) {
    listIndex_ = index;
    powerArmed_ = false;
    return true;
  }
  return handle(Action::Confirm, context);
}

bool UiState::clickKey(int row, int col) {
  if (screen_ != Screen::Password) return false;
  keyRow_ = row;
  keyCol_ = col;
  FrameContext context;
  return handle(Action::Confirm, context);
}

bool UiState::handleHome(Action action, const FrameContext& context) {
  switch (action) {
    case Action::Left:
    case Action::TabPrev:
      if (context.gameCount <= 0 || gameIndex_ <= 0) return false;
      --gameIndex_;
      return true;
    case Action::Right:
    case Action::TabNext:
      if (context.gameCount <= 0 || gameIndex_ + 1 >= context.gameCount) return false;
      ++gameIndex_;
      return true;
    case Action::Confirm:
      if (context.gameCount <= 0) return false;
      commands_.push_back(Command{CommandType::Launch, gameIndex_, {}, {}, 0});
      return true;
    case Action::Start:
      screen_ = Screen::Settings;
      tab_ = SettingsTab::Controllers;
      listIndex_ = 0;
      powerArmed_ = false;
      return true;
    default:
      return false;
  }
}

bool UiState::nudgeVolume(int delta) {
  const int next = std::clamp(volume_ + delta, 0, 100);
  if (next == volume_) return false;
  volume_ = next;
  commands_.push_back(Command{CommandType::SetVolume, -1, {}, {}, volume_});
  return true;
}

bool UiState::confirmSettings(const FrameContext& context) {
  if (tab_ == SettingsTab::Volume) {
    menuSounds_ = !menuSounds_;
    commands_.push_back(Command{CommandType::ToggleMenuSounds, -1, {}, {}, menuSounds_ ? 1 : 0});
    return true;
  }
  if (tab_ == SettingsTab::System) {
    if (context.listCount <= 0 || listIndex_ < 0 || listIndex_ >= context.listCount) return false;
    if (!powerArmed_) {
      powerArmed_ = true;
      return true;
    }
    Command command;
    command.index = listIndex_;
    if (listIndex_ == 0) command.type = CommandType::Reboot;
    else if (listIndex_ == 1) command.type = CommandType::PowerOff;
    else command.type = CommandType::Quit;
    commands_.push_back(command);
    powerArmed_ = false;
    return true;
  }
  if (listIndex_ < 0 || listIndex_ >= static_cast<int>(context.items.size())) return false;
  const ListItemInfo& item = context.items[static_cast<std::size_t>(listIndex_)];
  const std::string label = listIndex_ < static_cast<int>(context.labels.size())
                                ? context.labels[static_cast<std::size_t>(listIndex_)]
                                : "";
  if (tab_ == SettingsTab::Controllers) {
    Command command;
    command.index = listIndex_;
    if (!item.paired) command.type = CommandType::BluetoothPair;
    else if (!item.connected) command.type = CommandType::BluetoothConnect;
    else command.type = CommandType::BluetoothDisconnect;
    commands_.push_back(command);
    return true;
  }
  if (tab_ == SettingsTab::Wifi) {
    if (item.inUse) {
      commands_.push_back(Command{CommandType::WifiDisconnect, listIndex_, label, {}, 0});
      return true;
    }
    if (item.secured) {
      screen_ = Screen::Password;
      keyRow_ = 0;
      keyCol_ = 0;
      password_.clear();
      passwordIndex_ = listIndex_;
      pendingSsid_ = label;
      return true;
    }
    commands_.push_back(Command{CommandType::WifiConnect, listIndex_, label, {}, 0});
    return true;
  }
  return false;
}

bool UiState::handleSettings(Action action, const FrameContext& context) {
  switch (action) {
    case Action::TabPrev:
    case Action::TabNext: {
      int index = static_cast<int>(tab_);
      index = action == Action::TabNext ? (index + 1) % 4 : (index + 3) % 4;
      tab_ = static_cast<SettingsTab>(index);
      listIndex_ = 0;
      powerArmed_ = false;
      return true;
    }
    case Action::Up:
      if (context.listCount <= 0 || listIndex_ <= 0) return false;
      --listIndex_;
      powerArmed_ = false;
      return true;
    case Action::Down:
      if (context.listCount <= 0 || listIndex_ + 1 >= context.listCount) return false;
      ++listIndex_;
      powerArmed_ = false;
      return true;
    case Action::Left:
      if (tab_ != SettingsTab::Volume) return false;
      return nudgeVolume(-5);
    case Action::Right:
      if (tab_ != SettingsTab::Volume) return false;
      return nudgeVolume(5);
    case Action::Back:
      if (powerArmed_) {
        powerArmed_ = false;
        return true;
      }
      screen_ = Screen::Home;
      return true;
    case Action::Scan:
      if (tab_ == SettingsTab::Controllers) {
        commands_.push_back(Command{CommandType::BluetoothScan, -1, {}, {}, 0});
        return true;
      }
      if (tab_ == SettingsTab::Wifi) {
        commands_.push_back(Command{CommandType::WifiScan, -1, {}, {}, 0});
        return true;
      }
      return false;
    case Action::Trust:
      if (tab_ != SettingsTab::Controllers || listIndex_ < 0 ||
          listIndex_ >= static_cast<int>(context.items.size())) {
        return false;
      }
      commands_.push_back(Command{CommandType::BluetoothTrust, listIndex_, {}, {}, 0});
      return true;
    case Action::Confirm:
      return confirmSettings(context);
    default:
      return false;
  }
}

bool UiState::handlePassword(Action action) {
  const int cols = keyRow_ == 4 ? 2 : 10;
  switch (action) {
    case Action::Left:
      if (keyCol_ <= 0) return false;
      --keyCol_;
      return true;
    case Action::Right:
      if (keyCol_ + 1 >= cols) return false;
      ++keyCol_;
      return true;
    case Action::Up: {
      if (keyRow_ <= 0) return false;
      const int previous = keyRow_;
      --keyRow_;
      if (previous == 4) keyCol_ = keyCol_ == 0 ? 0 : 5;
      return true;
    }
    case Action::Down:
      if (keyRow_ >= 4) return false;
      ++keyRow_;
      if (keyRow_ == 4) keyCol_ = keyCol_ >= 5 ? 1 : 0;
      return true;
    case Action::Back:
      password_.clear();
      screen_ = Screen::Settings;
      return true;
    case Action::Confirm: {
      const KeyCap key = keyAt(keyRow_, keyCol_);
      if (key.kind == KeyKind::Backspace) {
        if (password_.empty()) return false;
        password_.pop_back();
        return true;
      }
      if (key.kind == KeyKind::Ok) {
        commands_.push_back(Command{CommandType::WifiConnect, passwordIndex_, pendingSsid_, password_, 0});
        password_.clear();
        screen_ = Screen::Settings;
        return true;
      }
      if (password_.size() >= 64) return false;
      password_.push_back(key.ch);
      return true;
    }
    default:
      return false;
  }
}

}  // namespace arcarini

#pragma once

namespace arcarini {

class Sfx {
 public:
  bool open();
  void close();
  void setEnabled(bool enabled);
  void setVolume(int percent);
  void playNavigate();
  void playConfirm();
  void playBack();
  void playError();

 private:
  struct Chunk;
  void play(void* chunk);
  void* makeTone(float frequency, int milliseconds, float gain);
  void* makePhrase(float first, int firstMs, float second, int secondMs, float gain);

  bool open_ = false;
  bool enabled_ = true;
  void* navigate_ = nullptr;
  void* confirm_ = nullptr;
  void* back_ = nullptr;
  void* error_ = nullptr;
};

}  // namespace arcarini

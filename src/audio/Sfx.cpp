#include "audio/Sfx.hpp"

#include <SDL.h>
#include <SDL_mixer.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace arcarini {
namespace {

Mix_Chunk* makeSamples(const std::vector<std::int16_t>& samples) {
  auto* chunk = static_cast<Mix_Chunk*>(SDL_malloc(sizeof(Mix_Chunk)));
  if (!chunk) return nullptr;
  chunk->allocated = 1;
  chunk->volume = MIX_MAX_VOLUME;
  chunk->alen = static_cast<Uint32>(samples.size() * sizeof(std::int16_t));
  chunk->abuf = static_cast<Uint8*>(SDL_malloc(chunk->alen));
  if (!chunk->abuf) {
    SDL_free(chunk);
    return nullptr;
  }
  std::memcpy(chunk->abuf, samples.data(), chunk->alen);
  return chunk;
}

}  // namespace

void* Sfx::makeTone(float frequency, int milliseconds, float gain) {
  constexpr int kRate = 22050;
  const int count = std::max(1, kRate * milliseconds / 1000);
  std::vector<std::int16_t> samples(static_cast<std::size_t>(count));
  for (int i = 0; i < count; ++i) {
    const float env = 1.f - static_cast<float>(i) / static_cast<float>(count);
    const float phase = frequency * static_cast<float>(i) / static_cast<float>(kRate);
    const float square = std::fmod(phase, 1.f) < 0.5f ? 1.f : -1.f;
    samples[static_cast<std::size_t>(i)] =
        static_cast<std::int16_t>(square * env * env * gain * 32767.f);
  }
  return makeSamples(samples);
}

void* Sfx::makePhrase(float first, int firstMs, float second, int secondMs, float gain) {
  constexpr int kRate = 22050;
  const int a = std::max(1, kRate * firstMs / 1000);
  const int b = std::max(1, kRate * secondMs / 1000);
  std::vector<std::int16_t> samples(static_cast<std::size_t>(a + b));
  auto fill = [&](int offset, int count, float frequency) {
    for (int i = 0; i < count; ++i) {
      const float env = 1.f - static_cast<float>(i) / static_cast<float>(count);
      const float phase = frequency * static_cast<float>(i) / static_cast<float>(kRate);
      const float square = std::fmod(phase, 1.f) < 0.5f ? 1.f : -1.f;
      samples[static_cast<std::size_t>(offset + i)] =
          static_cast<std::int16_t>(square * env * env * gain * 32767.f);
    }
  };
  fill(0, a, first);
  fill(a, b, second);
  return makeSamples(samples);
}

bool Sfx::open() {
  close();
  if (Mix_OpenAudio(22050, AUDIO_S16SYS, 1, 512) != 0) return false;
  Mix_AllocateChannels(8);
  navigate_ = makeTone(880.f, 36, 0.10f);
  confirm_ = makePhrase(523.f, 48, 784.f, 72, 0.12f);
  back_ = makePhrase(392.f, 40, 262.f, 64, 0.10f);
  error_ = makeTone(110.f, 150, 0.16f);
  open_ = true;
  setVolume(70);
  return true;
}

void Sfx::close() {
  auto freeChunk = [](void*& chunk) {
    if (!chunk) return;
    Mix_FreeChunk(static_cast<Mix_Chunk*>(chunk));
    chunk = nullptr;
  };
  if (open_) Mix_HaltChannel(-1);
  freeChunk(navigate_);
  freeChunk(confirm_);
  freeChunk(back_);
  freeChunk(error_);
  if (open_) Mix_CloseAudio();
  open_ = false;
}

void Sfx::setEnabled(bool enabled) { enabled_ = enabled; }

void Sfx::setVolume(int percent) {
  if (percent < 0) percent = 0;
  if (percent > 100) percent = 100;
  if (open_) Mix_Volume(-1, percent * 96 / 100);
}

void Sfx::play(void* chunk) {
  if (!open_ || !enabled_ || !chunk) return;
  Mix_PlayChannel(-1, static_cast<Mix_Chunk*>(chunk), 0);
}

void Sfx::playNavigate() { play(navigate_); }
void Sfx::playConfirm() { play(confirm_); }
void Sfx::playBack() { play(back_); }
void Sfx::playError() { play(error_); }

}  // namespace arcarini

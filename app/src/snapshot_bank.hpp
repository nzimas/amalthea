#pragma once
// A bank of SNAPSHOTS (64 a session in every appliance). A slot never stored takes no memory, and copies of a bank
// (the undo history's, a session being saved) share their snapshots until one is written: bank[k] = ... changes this
// copy only. Used as an array; read through a const bank, an empty slot is a blank snapshot.
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
namespace amalthea {
template <class T, int N> class SnapshotBank {
  std::array<std::shared_ptr<T>, size_t(N)> slot{};
public:
  bool has(size_t k) const { return k < size_t(N) && slot[k] != nullptr; }
  const T &operator[](size_t k) const {
    static const T blank{};
    return slot[k] ? *slot[k] : blank;
  }
  T &operator[](size_t k) {   // (to write: made if empty, its own if another copy holds it)
    auto &p = slot[k];
    if (!p) p = std::make_shared<T>();
    else if (p.use_count() > 1) p = std::make_shared<T>(*p);
    else std::atomic_thread_fence(std::memory_order_acquire);
    return *p;
  }
};
// CRC-32 as the session files use it (the polynomial 0xedb88320), eight bits a step.
inline uint32_t sessionCrc(const uint8_t *b, size_t n) {
  static const std::array<uint32_t, 256> table = [] {
    std::array<uint32_t, 256> t{};
    for (uint32_t i = 0; i < 256; ++i) { uint32_t c = i; for (int j = 0; j < 8; ++j) c = (c >> 1) ^ (0xedb88320u & (0u - (c & 1))); t[i] = c; }
    return t;
  }();
  uint32_t c = ~0u;
  for (size_t i = 0; i < n; ++i) c = table[(c ^ b[i]) & 255] ^ (c >> 8);
  return ~c;
}
} // namespace amalthea

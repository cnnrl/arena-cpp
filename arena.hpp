#pragma once

#include <cstddef>

class Arena {
public:
  Arena(size_t n);
  ~Arena();
  void* allocate(std::size_t size, std::size_t width);
  void reset();
private:
  char* m_start;
  std::size_t m_size;
  std::size_t m_pos;
};


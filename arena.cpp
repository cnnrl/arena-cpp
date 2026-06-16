#include "arena.hpp"
#include <memory>

Arena::Arena(size_t n):
  m_size (n),
  m_pos (0),
  m_start(static_cast<char*>(::operator new(n)))
{}

Arena::~Arena(){
  ::operator delete(m_start);
}

void* Arena::allocate(std::size_t size, std::size_t width) {
  char* curr_ptr {m_start + m_pos};
  std::size_t free {m_size - m_pos};
  void* aligned_ptr {curr_ptr};

  if (std::align(width, size, aligned_ptr, free) == nullptr) {
    throw std::bad_alloc();
  }

  m_pos = static_cast<char*>(aligned_ptr) - m_start + size;

  return aligned_ptr;
}

void Arena::reset() {
  m_pos = 0;
}


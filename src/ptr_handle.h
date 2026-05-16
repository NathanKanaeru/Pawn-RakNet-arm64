/*
 * Pointer-to-handle mapping for 64-bit compatibility.
 * On 64-bit systems, pointers cannot fit in a 32-bit AMX cell,
 * so we use an integer handle that maps to the actual pointer.
 */

#ifndef PAWNRAKNET_PTR_HANDLE_H_
#define PAWNRAKNET_PTR_HANDLE_H_

#include <unordered_map>
#include <cstdint>

#ifndef PAWNRAKNET_64BIT
#if defined(__LP64__) || defined(_LP64) || defined(__aarch64__) || defined(__x86_64__)
#define PAWNRAKNET_64BIT
#endif
#endif

class PtrHandleRegistry {
 public:
  static PtrHandleRegistry &Get() {
    static PtrHandleRegistry instance;
    return instance;
  }

  cell ToHandle(void *ptr) {
#ifdef PAWNRAKNET_64BIT
    if (!ptr) return 0;
    auto it = ptr_to_handle_.find(ptr);
    if (it != ptr_to_handle_.end()) return it->second;
    cell handle = ++next_handle_;
    ptr_to_handle_[ptr] = handle;
    handle_to_ptr_[handle] = ptr;
    return handle;
#else
    return reinterpret_cast<cell>(ptr);
#endif
  }

  void *ToPtr(cell handle) {
#ifdef PAWNRAKNET_64BIT
    if (!handle) return nullptr;
    auto it = handle_to_ptr_.find(handle);
    if (it != handle_to_ptr_.end()) return it->second;
    return nullptr;
#else
    return reinterpret_cast<void *>(handle);
#endif
  }

  void Remove(void *ptr) {
#ifdef PAWNRAKNET_64BIT
    auto it = ptr_to_handle_.find(ptr);
    if (it != ptr_to_handle_.end()) {
      handle_to_ptr_.erase(it->second);
      ptr_to_handle_.erase(it);
    }
#else
    (void)ptr;
#endif
  }

 private:
  PtrHandleRegistry() = default;

#ifdef PAWNRAKNET_64BIT
  std::unordered_map<void *, cell> ptr_to_handle_;
  std::unordered_map<cell, void *> handle_to_ptr_;
  cell next_handle_{0};
#endif
};

inline cell ptr_to_cell(void *ptr) {
  return PtrHandleRegistry::Get().ToHandle(ptr);
}

inline void *cell_to_ptr(cell handle) {
  return PtrHandleRegistry::Get().ToPtr(handle);
}

inline void remove_ptr_handle(void *ptr) {
  PtrHandleRegistry::Get().Remove(ptr);
}

#endif  // PAWNRAKNET_PTR_HANDLE_H_

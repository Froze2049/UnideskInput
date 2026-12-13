#pragma once

#include <string>

#include "il2cpp/il2cpp_runtime.h"

namespace unideskinput {

class UnityUtils {
 public:
  static void** FindInternalCallPointer(void* func);
  static void** FindHoyoGameInternalCallPointer(void* func);
  static void* FindSetKeyStateFunction(void* entry);
  static bool StringContainsAscii(
      il2cpp::core::Il2CppRuntime* runtime, void* str, const char* needle);
  static std::string StringToUtf8(
      il2cpp::core::Il2CppRuntime* runtime, void* str);
};

}  // namespace unideskinput

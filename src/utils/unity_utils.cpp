#include "utils/unity_utils.h"

#include <cstdint>
#include <cstring>

#include "games/game.h"
#include "games/game_registry.h"
#include "utils/aarch64.h"

namespace unideskinput {

using namespace aarch64;

void** UnityUtils::FindInternalCallPointer(void* func) {
  const Game* game = GameRegistry::GetCurrentGame();
  if (game != nullptr && game->IsHoyoGame()) {
    return FindHoyoGameInternalCallPointer(func);
  }

  uint32_t* p = reinterpret_cast<uint32_t*>(func);

  // Skip indirect calls
  while (IsB(*p)) {
    p = GetBranchTarget(p);
  }

  p = FindAdrlString(p, "UnityEngine");
  if (p == nullptr) {
    return nullptr;
  }

  if (IsAdrpLdr(p - 3)) {
    return reinterpret_cast<void**>(GetAdrpLdrTarget(p - 3));
  }

  // Newer Unity version? Confirmed in 2022.3.62
  if (IsAdrpLdr(p - 6)) {
    return reinterpret_cast<void**>(GetAdrpLdrTarget(p - 6));
  }

  return nullptr;
}

void** UnityUtils::FindHoyoGameInternalCallPointer(void* func) {
  uint32_t* p = reinterpret_cast<uint32_t*>(func);

  // Find first ADRL instruction
  while (!IsRet(*p) && !IsAdrl(p)) {
    p++;
  }

  if (!IsAdrl(p)) {
    return nullptr;
  }

  intptr_t base = reinterpret_cast<intptr_t>(GetAdrlTarget(p));
  p += 2;

  intptr_t offset = 0;
  // LDR X0, [X8,#0xC48]
  if (IsLdr(*p)) {
    offset = GetLdrImmediate(*p);
  }
  // MOV W9, #0x96A8; LDR X0, [X8,X9]
  else if (IsMovz(*p)) {
    offset = GetMovzImmediate(*p);
  }
  // Invalid instruction layout
  else {
    return nullptr;
  }

  return reinterpret_cast<void**>(base + offset);
}

void* UnityUtils::FindSetKeyStateFunction(void* entry) {
  constexpr int X19 = 19;
  constexpr int X20 = 20;
  constexpr int SP = 31;

  uint32_t* p = reinterpret_cast<uint32_t*>(entry);

  // Find "MOV W1, #1; BL UnitySetKeyboardKeyState"
  bool found = false;
  while (!IsRet(*p)) {
    if (*p == 0x52800021 && IsBl(*(p + 1))) {
      p = GetBranchTarget(p + 1);
      found = true;
      break;
    }
    p++;
  }
  if (!found) {
    return nullptr;
  }

  // Skip indirect calls
  while (IsB(*p)) {
    p = GetBranchTarget(p);
  }

  // Find previous function: UnitySetKeyState
  for (int i = 0; i < 100; i++) {
    p--;

    if (IsStpPreIndex(*p, X20, X19, SP)) {
      return reinterpret_cast<void*>(p);
    }
  }

  return nullptr;
}

bool UnityUtils::StringContainsAscii(
    il2cpp::core::Il2CppRuntime* runtime, void* str, const char* needle) {
  if (runtime == nullptr || str == nullptr || needle == nullptr || *needle == '\0') {
    return false;
  }

  const char16_t* chars = runtime->Il2CppString_GetChars(str);
  const int length = runtime->Il2CppString_GetLength(str);
  if (chars == nullptr || length <= 0) {
    return false;
  }

  const int needle_length = static_cast<int>(strlen(needle));
  if (needle_length > length) {
    return false;
  }

  // Only ASCII is searched; every non-ASCII code unit is greater than 0x7F, so
  // it can never match a byte of the needle.
  for (int i = 0; i + needle_length <= length; i++) {
    int j = 0;
    while (j < needle_length && chars[i + j] == static_cast<char16_t>(needle[j])) {
      j++;
    }
    if (j == needle_length) {
      return true;
    }
  }
  return false;
}

std::string UnityUtils::StringToUtf8(
    il2cpp::core::Il2CppRuntime* runtime, void* str) {
  if (runtime == nullptr || str == nullptr) {
    return {};
  }

  const char16_t* chars = runtime->Il2CppString_GetChars(str);
  const int length = runtime->Il2CppString_GetLength(str);
  if (chars == nullptr || length <= 0) {
    return {};
  }

  std::string utf8;
  utf8.reserve(static_cast<std::size_t>(length));
  for (int i = 0; i < length; i++) {
    uint32_t code_point = chars[i];
    // Combine a UTF-16 surrogate pair into one code point.
    if (code_point >= 0xD800 && code_point <= 0xDBFF && i + 1 < length) {
      const uint32_t low = chars[i + 1];
      if (low >= 0xDC00 && low <= 0xDFFF) {
        code_point = 0x10000 + ((code_point - 0xD800) << 10) + (low - 0xDC00);
        i++;
      }
    }

    if (code_point <= 0x7F) {
      utf8.push_back(static_cast<char>(code_point));
    } else if (code_point <= 0x7FF) {
      utf8.push_back(static_cast<char>(0xC0 | (code_point >> 6)));
      utf8.push_back(static_cast<char>(0x80 | (code_point & 0x3F)));
    } else if (code_point <= 0xFFFF) {
      utf8.push_back(static_cast<char>(0xE0 | (code_point >> 12)));
      utf8.push_back(static_cast<char>(0x80 | ((code_point >> 6) & 0x3F)));
      utf8.push_back(static_cast<char>(0x80 | (code_point & 0x3F)));
    } else {
      utf8.push_back(static_cast<char>(0xF0 | (code_point >> 18)));
      utf8.push_back(static_cast<char>(0x80 | ((code_point >> 12) & 0x3F)));
      utf8.push_back(static_cast<char>(0x80 | ((code_point >> 6) & 0x3F)));
      utf8.push_back(static_cast<char>(0x80 | (code_point & 0x3F)));
    }
  }
  return utf8;
}

}  // namespace unideskinput

#include "utils/assemble_utils.h"

#include "utils/aarch64.h"
#include "utils/memory_utils.h"

namespace unideskinput {

using namespace aarch64;

void* AssembleUtils::FindFirstADRLTarget(void* func) {
  uint32_t* p = reinterpret_cast<uint32_t*>(func);

  while (!IsRet(*p)) {
    if (IsAdrl(p)) {
      return GetAdrlTarget(p);
    }
    p++;
  }

  return nullptr;
}

void* AssembleUtils::FindFirstADRTarget(void* func) {
  uint32_t* p = reinterpret_cast<uint32_t*>(func);

  while (!IsRet(*p)) {
    if (IsAdr(*p)) {
      return reinterpret_cast<void*>(GetAdrTarget(p));
    }
    p++;
  }

  return nullptr;
}

void* AssembleUtils::FindFirstBLTarget(void* func) {
  uint32_t* p = reinterpret_cast<uint32_t*>(func);

  while (!IsRet(*p)) {
    if (IsBl(*p)) {
      return GetBranchTarget(p);
    }
    p++;
  }

  return nullptr;
}

void* AssembleUtils::FindFirstBTarget(void* func) {
  uint32_t* p = reinterpret_cast<uint32_t*>(func);

  while (!IsRet(*p)) {
    if (IsB(*p)) {
      return GetBranchTarget(p);
    }
    p++;
  }

  return nullptr;
}

void* AssembleUtils::SkipIndirectCalls(void* func) {
  uint32_t* p = reinterpret_cast<uint32_t*>(func);

  while (IsB(*p)) {
    p = GetBranchTarget(p);
  }

  return p;
}

void* AssembleUtils::FindSwitchCase(void* func, int index) {
  int16_t* jump_table = reinterpret_cast<int16_t*>(FindFirstADRLTarget(func));
  if (jump_table == nullptr) {
    return nullptr;
  }

  void* switch_start = FindFirstADRTarget(func);
  if (switch_start == nullptr) {
    return nullptr;
  }

  return reinterpret_cast<void*>(reinterpret_cast<intptr_t>(switch_start) + jump_table[index] * 4);
}

void* AssembleUtils::FindFirstBL(void* func, void* target, int limit) {
  uint32_t* p = reinterpret_cast<uint32_t*>(func);

  int counter = 0;

  while (counter < limit) {
    if (IsBl(*p)) {
      uint32_t* p2 = GetBranchTarget(p);
      while (p2 != target && IsB(*p2)) {
        p2 = GetBranchTarget(p2);
      }
      if (p2 == target) {
        return p;
      }
    }
    p++;
    counter++;
  }

  return nullptr;
}

bool AssembleUtils::IsBL(void* addr, void* target) {
  uint32_t* p = reinterpret_cast<uint32_t*>(addr);
  if (!IsBl(*p)) {
    return false;
  }

  uint32_t* p2 = GetBranchTarget(p);
  while (p2 != target && IsB(*p2)) {
    p2 = GetBranchTarget(p2);
  }

  return p2 == target;
}

namespace {

// Redirect overwrites the first three instructions of the function, so the stub
// replays them and branches back to the fourth instruction of the function.
void WriteOriginalStub(void* func, void* stub) {
  constexpr intptr_t kPatchSize = 3 * static_cast<intptr_t>(sizeof(uint32_t));
  const intptr_t func_address = reinterpret_cast<intptr_t>(func);
  const intptr_t stub_address = reinterpret_cast<intptr_t>(stub);
  const uint32_t* original = reinterpret_cast<const uint32_t*>(func);

  std::vector<uint32_t> instructions{original[0], original[1], original[2]};
  const std::vector<uint32_t> jump_back = BuildAdrpAdd(
      8, stub_address + kPatchSize, func_address + kPatchSize);
  instructions.insert(instructions.end(), jump_back.begin(), jump_back.end());
  instructions.push_back(BuildBr(8));

  MemoryUtils::WriteMemory(stub,
      reinterpret_cast<uint8_t*>(instructions.data()),
      instructions.size() * sizeof(uint32_t));
}

}  // namespace

void AssembleUtils::Redirect(void* func, void* hook_func) {
  func = SkipIndirectCalls(func);
  intptr_t addr = reinterpret_cast<intptr_t>(func);
  intptr_t target = reinterpret_cast<intptr_t>(hook_func);

  // ADRP x8, addr; ADD x8, x8, target; BR x8
  std::vector<uint32_t> instructions = BuildAdrpAdd(8, addr, target);
  instructions.push_back(BuildBr(8));

  MemoryUtils::WriteMemory(func,
      reinterpret_cast<uint8_t*>(instructions.data()),
      instructions.size() * sizeof(uint32_t));
}

void AssembleUtils::Hook(void* func, void* hook_func, void* original_func_stub) {
  func = SkipIndirectCalls(func);
  WriteOriginalStub(func, original_func_stub);
  Redirect(func, hook_func);
}

}  // namespace unideskinput

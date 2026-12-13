#pragma once

namespace unideskinput {

// Generates an executable stub that AssembleUtils::Hook fills with the
// overwritten prologue of the original function and a branch back to the rest
// of it. Calling the stub therefore runs the original function.
#define UDI_GENERATE_STUB(name)                        \
  __attribute__((noinline, used)) static void name() { \
    __asm__ volatile(                                  \
        "nop\n\t"                                      \
        "nop\n\t"                                      \
        "nop\n\t"                                      \
        "nop\n\t"                                      \
        "nop\n\t"                                      \
        "nop\n\t"                                      \
        "nop\n\t"                                      \
        "nop\n\t");                                    \
  }

class AssembleUtils {
 public:
  static void* FindFirstADRLTarget(void* func);
  static void* FindFirstADRTarget(void* func);
  static void* FindFirstBLTarget(void* func);
  static void* FindFirstBTarget(void* func);
  static void* FindSwitchCase(void* func, int index);
  static void* FindFirstBL(void* func, void* target, int limit);
  static bool IsBL(void* func, void* target);
  static void* SkipIndirectCalls(void* func);
  static void Redirect(void* func, void* hook_func);
  static void Hook(void* func, void* hook_func, void* original_func_stub);
};

}  // namespace unideskinput

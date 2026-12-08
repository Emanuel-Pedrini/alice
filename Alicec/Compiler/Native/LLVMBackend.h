#ifndef LLVM_BACKEND_H
#define LLVM_BACKEND_H
#include "Headers/AIR.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Struct__LLVMBackendContext LLVMBackendContext;
typedef LLVMBackendContext* LLVMBackendContextRef;

LLVMBackendContextRef NewLLVMBackendContext(const char* ModuleName);
void LLVMBackendCompileFromAIR(LLVMBackendContextRef Context, AliceIRModule* AIRModule);
int LLVMBackendEmit(LLVMBackendContextRef Context, const char* OutputFileName);
void LLVMBackendDestroy(LLVMBackendContextRef Context);
void LLVMBackendCompileAliceIRFunction(LLVMBackendContextRef Context, AliceIRFunction* Function);
void LLVMBackendCompileAliceBlock(LLVMBackendContextRef Context, AliceIRBlock* Block);
void LLVMBackednCompileAliceInstruction(LLVMBackendContextRef Context, AliceIRInstruction* Instruction);
int LLVMBackendVerifyModule(LLVMBackendContextRef Context);
void LLVMBackendOptimize(LLVMBackendContextRef Context, int Level);
#ifdef __cplusplus
}
#endif

#endif
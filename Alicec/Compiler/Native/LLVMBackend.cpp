#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#pragma push_macro("True")
#pragma push_macro("False")
#undef True
#undef False
#include <llvm/IR/IRBuilder.h>
#pragma pop_macro("True")
#pragma pop_macro("False")
#include <llvm/IR/Verifier.h>
#include <llvm/Support/FileSystem.h>
#include <llvm/Support/TargetSelect.h>
#include <llvm/Target/TargetMachine.h>
#include <llvm/Target/TargetOptions.h>
#include <llvm/MC/TargetRegistry.h>
#include <llvm/IR/LegacyPassManager.h>
#include <llvm/TargetParser/Host.h>
#include <llvm/Passes/PassBuilder.h>

#include <memory>
#include <string>

#include "LLVMBackend.h"
#include "Headers/AliceDevelopmentTypes.h"

using namespace llvm;

struct Struct__LLVMBackendContext
{
    llvm::LLVMContext Context;
    llvm::Module AliceModule;
    llvm::IRBuilder<> Builder;
    std::unique_ptr<llvm::TargetMachine> TargetMachine;
    explicit Struct__LLVMBackendContext(const char* ModuleName)
        : AliceModule(ModuleName, Context), Builder(Context) 
        {
            llvm::InitializeNativeTarget();
            llvm::InitializeNativeTargetAsmPrinter();
            llvm::Triple TT(llvm::sys::getDefaultTargetTriple());
            std::string Error;
            const llvm::Target* T = llvm::TargetRegistry::lookupTarget(TT, Error);
            if (!T) {
                llvm::errs() << "Target not found.\n";
                return;
            }
            llvm::TargetOptions Options;
            TargetMachine = std::unique_ptr<llvm::TargetMachine>(T -> createTargetMachine(TT, "generic", "", Options, llvm::Reloc::PIC_));
            AliceModule.setDataLayout(TargetMachine -> createDataLayout());
            AliceModule.setTargetTriple(TT);
        }
};

extern "C" LLVMBackendContextRef NewLLVMBackendContext(const char* ModuleName)
{
    return new Struct__LLVMBackendContext(ModuleName);
}

extern "C" int LLVMBackendEmit(LLVMBackendContextRef Context, const char* OutputFileName)
{
    std::error_code ErrorCode;
    llvm::raw_fd_ostream Out(OutputFileName, ErrorCode, llvm::sys::fs::OF_Text);
    if (ErrorCode) 
    {
        llvm::errs() << "" << OutputFileName << ": " << ErrorCode.message() << "\n";
        return 0;
    }
    Context -> AliceModule.print(Out, nullptr);
    return 1;
}

extern "C" void LLVMBackendDestroy(LLVMBackendContextRef Context)
{
    delete Context;
}

extern "C" void LLVMBackendCompileFromAIR(LLVMBackendContextRef Context, AliceIRModule* AIRModule)
{
    for (int i = 0; i < AIRModule -> FunctionNames -> VSize; i++)
    {
        AliceString* FunctionName = *((AliceString**)GetAlVector(AIRModule -> FunctionNames, 0));
        AliceIRFunction* Function = *((AliceIRFunction**)GetAlDictionary(AIRModule -> Functions, FunctionName));
        Function -> Slots;
        LLVMBackendCompileAliceIRFunction(Context, Function);
    }
}

void LLVMBackendCompileAliceIRFunction(LLVMBackendContextRef Context, AliceIRFunction* Function) 
{
    for (int i = 0 ; i < Function -> BlockNames -> VSize; i++)
    {
        AliceString* BlockName = *((AliceString**)GetAlVector(Function -> BlockNames, i));
        AliceIRBlock* Block = *((AliceIRBlock**)GetAlDictionary(Function -> Blocks, BlockName));
       LLVMBackendCompileAliceBlock(Context, Block);
    }
}

void LLVMBackendCompileAliceBlock(LLVMBackendContextRef Context, AliceIRBlock* Block)
{
    for (int i = 0 ; i < Block -> Instructions -> Elements -> VSize ; i++)
    {
        AliceIRInstruction* Instruction = *((AliceIRInstruction**)GetAlVector(Block -> Instructions -> Elements, i));
    }
}

void LLVMBackednCompileAliceInstruction(LLVMBackendContextRef Context, AliceIRInstruction* Instruction)
{
    switch (Instruction -> Type -> Kind)
    {
        case AliceIROpcode_Return:
            /* code */
            break;
        
        default:
            break;
    }
}

extern "C" void LLVMBackendOptimize(LLVMBackendContextRef Context, int Level)
{
    if (Level < 0) Level = 0;
    llvm::OptimizationLevel OpLevel;
    switch (Level) 
    {
        case 0: OpLevel = llvm::OptimizationLevel::O0; break;
        case 1: OpLevel = llvm::OptimizationLevel::O1; break;
        case 2: OpLevel = llvm::OptimizationLevel::O2; break;
        case 3: OpLevel = llvm::OptimizationLevel::O3; break;
        default: OpLevel = llvm::OptimizationLevel::O1; break;
    }
    llvm::LoopAnalysisManager LoopManager;
    llvm::FunctionAnalysisManager FunctionManager;
    llvm::CGSCCAnalysisManager CGSCCManager;
    llvm::ModuleAnalysisManager ModuleManager;
    llvm::PassBuilder PassBuilder(Context -> TargetMachine.get());
    PassBuilder.registerModuleAnalyses(ModuleManager);
    PassBuilder.registerCGSCCAnalyses(CGSCCManager);
    PassBuilder.registerFunctionAnalyses(FunctionManager);
    PassBuilder.registerLoopAnalyses(LoopManager);
    PassBuilder.crossRegisterProxies(LoopManager, FunctionManager, CGSCCManager, ModuleManager);
    PassBuilder.buildPerModuleDefaultPipeline(OpLevel).run(Context -> AliceModule, ModuleManager);
}

extern "C" int LLVMBackendVerifyModule(LLVMBackendContextRef Context) 
{
    return !llvm::verifyModule(Context -> AliceModule, &llvm::errs());
}
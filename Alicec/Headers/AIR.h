#ifndef _IntermediateRepresentationH_
#define _IntermediateRepresentationH_

#include "Headers/AliceTypes.h"
#include "Headers/Parser.h"
#include "Headers/AliceMemoryManagement.h"
#include "Headers/ForwardInclude.h"

#define EntryBlockMacro "entry"

extern Usize AliceValueIDManager;
extern Usize AliceInstructionIDManager;

typedef struct Struct__AliceIRValue AliceIRValue;
typedef struct Struct__AliceInstructionType AliceInstructionType;
typedef struct Struct__AliceIRInstruction AliceIRInstruction;
typedef struct Struct__AliceIRBlock AliceIRBlock;
typedef struct Struct__AliceIRFunction AliceIRFunction;
typedef struct Struct__AliceIRModule AliceIRModule;
typedef struct Struct__AliceIRBuilder AliceIRBuilder;
typedef struct Struct__AliceIRContext AliceIRContext;
typedef struct Struct__AliceIRSlot AliceIRSlot;

typedef enum Enum__AliceIRValueKind
{
    IRValue_None,
    IRValue_Constant,
    IRValue_Temporary,
    IRValue_Slot,
    IRValue_Type
} ALiceIRValueKind;

#define OpCode(K) extern const AliceInstructionType ConstantPointerTo##K;
typedef enum Enum__AliceInstructionOpcodeKind
{
    AliceIROpcode_IAddition = -1,
    AliceIROpcode_ISubtraction = -2,
    AliceIROpcode_IDivision = -3,
    AliceIROpcode_IMultiplication = -4,
    
    AliceIROpcode_UAddition = 1,
    AliceIROpcode_USubtraction = 2,
    AliceIROpcode_UDivision = 3,
    AliceIROpcode_UMultiplication = 4,

    AliceIROpcode_Store = 5,
    AliceIROpcode_Load = 6,
    AliceIROpcode_Return = 256,
    AliceIROpcode_ReturnNull = 512,
    AliceIROpcode_Go = 1028,
    AliceIROpcode_ConditionalGo,
    AliceIROpcode_Unreachable
} AliceInstructionOpcodeKind;

OpCode(AliceIROpcode_IAddition)
OpCode(AliceIROpcode_ISubtraction)
OpCode(AliceIROpcode_IDivision)
OpCode(AliceIROpcode_IMultiplication)
OpCode(AliceIROpcode_UAddition)
OpCode(AliceIROpcode_USubtraction)
OpCode(AliceIROpcode_UDivision)
OpCode(AliceIROpcode_UMultiplication)
OpCode(AliceIROpcode_Store)
OpCode(AliceIROpcode_Load)
OpCode(AliceIROpcode_Return)
OpCode(AliceIROpcode_ReturnNull)
OpCode(AliceIROpcode_Go)
OpCode(AliceIROpcode_ConditionalGo)
OpCode(AliceIROpcode_Unreachable)

struct Struct__AliceIRValue
{
    Usize ID;
    ALiceIRValueKind Kind;

    AliceNumericType NumType;
    Dsize IntegerValue;
    double FloatingValue;
    AliceType* Type;
};

struct Struct__AliceInstructionType
{
    AliceInstructionOpcodeKind Kind;
};

struct Struct__AliceIRInstruction
{
    Usize ID;
    const AliceInstructionType* Type;
    AliceIRValue* Primary;
    AliceIRValue* Secondary;
    AliceIRValue* Tertiary;
};

struct Struct__AliceIRModule
{
    AliceString* Name;
    AliceVector* FunctionNames; // Vector<AliceString*>*
    AliceDictionary* Functions; // Vector<AliceIRFunction*>*
};

struct Struct__AliceIRBlock
{
    AliceString* Name;
    AliceStack* Instructions; // Vector<AliceIRInstruction*>*
};

struct Struct__AliceIRFunction
{
    AliceString* Name;
    AliceVector* Slots; // Vector<AliceIRSlot*>*
    Usize ParamCount;
    Usize BlockCount;
    Usize TemporaryCount;
    AliceType* ReturnType;
    AliceVector* BlockNames;
    AliceDictionary* Blocks; // Vector<AliceIRBlock*>*
};

struct Struct__AliceIRSlot
{
    AliceString* Name;
    AliceType* Type;
};

struct Struct__AliceIRContext
{
    
};

struct Struct__AliceIRBuilder
{
    AliceIRFunction* CurrentFunction;
    AliceIRBlock* CurrentBlock;
    AliceIRModule* CurrentModule;
};

Bool IsTerminatorInstruction(AliceInstructionOpcodeKind Kind);

AliceIRBlock* NewAlIRBlock(CString Name);
AliceIRBlock* NewAlIRUniqueBlock(CString BaseName, AliceIRFunction* Function);
AliceInstructionType* NewAlInstructionType(AliceInstructionOpcodeKind Kind);
AliceIRInstruction* NewAlInstruction(const AliceInstructionType* Type, AliceIRValue* Primary, AliceIRValue* Secondary, AliceIRValue* Tertiary);
AliceIRValue* NewAlIRValue(ALiceIRValueKind Kind, AliceType* Type);
AliceIRFunction* NewAlIRFunction(CString Name, AliceType* ReturnType);
AliceIRBuilder* NewAlIRBuilder();
AliceIRContext* NewAlIRContext();
AliceIRModule* NewAlIRModule(CString Name);
AliceIRSlot* NewAlIRSlot(CString Name, AliceType* Type);

Void NewAlIRBlockInstruction(AliceIRBlock* Block, AliceIRInstruction* Instruction);
Void NewAlIRFunctionBlock(AliceIRFunction* Function, AliceIRBlock* Block);
Void NewAlIRModuleFunction(AliceIRModule* Module, AliceIRFunction* Function);

AliceIRModule* BuildIRFromTypedASTIRBuilder(AliceIRBuilder* Builder, ParserNode* AST);
Void BuildFromParserNodeIRBuilder(AliceIRBuilder* Builder, ParserNode* AST);
Void BuildFromFunctionImplIRBuilder(AliceIRBuilder* Builder, FunctionImplDeclaration* N);
Void BuildFromReturnIRBuilder(AliceIRBuilder* Builder, ReturnDeclaration* N);
static AliceIRValue* BuildFromExpressionIRBuilder(AliceIRBuilder* Builder, Expression* N);
Void BuildFromVariableAssignIRBuilder(AliceIRBuilder* Builder, VariableAssignDeclaration* N);
Void BuildFromMemberIRBuilder(AliceIRBuilder* Builder, MemberDeclaration* N);
Void BuildFromParserNodeIRBuilder(AliceIRBuilder* Builder, ParserNode* N);

Usize NewSlotIRBuilder(AliceIRBuilder* Builder, MemberDeclaration* Member);
Void NewAlIRInstructionIRBuilder(AliceIRBuilder* Builder, AliceIRInstruction* Instruction);
Void NewAlIRBlockIRBuilder(AliceIRBuilder* Builder, AliceIRBlock* Block);
Void NewAlIRFunctionIRBuilder(AliceIRBuilder* Builder, AliceIRFunction* Function);

Void ConversionToString__IRBuilder(AliceIRBuilder* Builder);
static AliceIRValue* NewAlIRFunctionLoadIRBuilder(AliceIRBuilder* Builder, Usize Slot, AliceType* Type);
#endif
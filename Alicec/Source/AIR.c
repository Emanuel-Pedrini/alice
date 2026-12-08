#include "Headers/AIR.h"
Usize AliceValueIDManager = 0;
Usize AliceInstructionIDManager = 0;

#define OpCodePtr(K) const AliceInstructionType ConstantPointerTo##K = { K };
OpCodePtr(AliceIROpcode_IAddition)
OpCodePtr(AliceIROpcode_ISubtraction)
OpCodePtr(AliceIROpcode_IDivision)
OpCodePtr(AliceIROpcode_IMultiplication)
OpCodePtr(AliceIROpcode_UAddition)
OpCodePtr(AliceIROpcode_USubtraction)
OpCodePtr(AliceIROpcode_UDivision)
OpCodePtr(AliceIROpcode_UMultiplication)
OpCodePtr(AliceIROpcode_Store)
OpCodePtr(AliceIROpcode_Load)
OpCodePtr(AliceIROpcode_Return)
OpCodePtr(AliceIROpcode_ReturnNull)
OpCodePtr(AliceIROpcode_Go)
OpCodePtr(AliceIROpcode_ConditionalGo)
OpCodePtr(AliceIROpcode_Unreachable)

Bool IsTerminatorInstruction(AliceInstructionOpcodeKind Kind)
{
    return (Bool)(Kind > 255);
}
AliceIRValue* NewAlIRValue(ALiceIRValueKind Kind, AliceType* Type)
{
    AliceValueIDManager++;
    AliceIRValue* Value = AlAllocate(sizeof(AliceIRValue));
    Value -> ID = AliceValueIDManager;
    Value -> Kind = Kind;
    Value -> Type = Type;
    return Value;
}

AliceString* ConversionToString__AliceIRValue(AliceIRValue* AlValue)
{

}

AliceInstructionType* NewAlInstructionType(AliceInstructionOpcodeKind Kind)
{
    AliceInstructionType* InstructionType = AlAllocate(sizeof(AliceInstructionType));
    InstructionType -> Kind = Kind;
    return InstructionType;
}

AliceIRInstruction* NewAlInstruction(const AliceInstructionType* Type, AliceIRValue* Primary, AliceIRValue* Secondary, AliceIRValue* Tertiary)
{
    AliceInstructionIDManager++;
    AliceIRInstruction* Instruction = AlAllocate(sizeof(AliceIRInstruction));
    Instruction -> Type = Type;
    Instruction -> Primary = Primary;
    Instruction -> Secondary = Secondary;
    Instruction -> ID = AliceInstructionIDManager;
    Instruction -> Tertiary = Tertiary;
    return Instruction;
}

AliceIRBlock* NewAlIRBlock(CString Name)
{
    
    AliceIRBlock* Block = AlAllocate(sizeof(AliceIRBlock));
    Block -> Instructions = NewAlStack(sizeof(AliceIRInstruction*));
    Block -> Name = AlStringFrom(Name);
    return Block;
}

AliceIRBlock* NewAlIRUniqueBlock(CString BaseName, AliceIRFunction* Function)
{
    char Buffer[32];
    snprintf(Buffer, sizeof(Buffer), ".%d", Function -> BlockCount);
    AliceString* Name = AlStringFrom(BaseName);
    AppendAlString(Name, Buffer);
    AliceIRBlock* UBlock = NewAlIRBlock(Name -> Chars);
    NewAlIRFunctionBlock(Function, UBlock);
    return UBlock;
}


AliceIRFunction* NewAlIRFunction(CString Name, AliceType* ReturnType)
{
    AliceIRFunction* Function = AlAllocate(sizeof(AliceIRFunction));
    Function -> Name = AlStringFrom(Name);
    Function -> BlockNames = NewAlVector(sizeof(AliceString*));
    Function -> Blocks = NewAlDictionary(sizeof(AliceIRBlock*));
    Function -> Slots = NewAlVector(sizeof(AliceIRSlot*));
    Function -> BlockCount = 0;
    Function -> TemporaryCount = 0;
    Function -> ParamCount = 0;
    Function -> ReturnType = ReturnType;
    return Function;
}

AliceIRModule* NewAlIRModule(CString Name)
{
    AliceIRModule* Module = AlAllocate(sizeof(AliceIRModule));
    Module -> Name = AlStringFrom(Name);
    Module -> Functions = NewAlDictionary(sizeof(AliceIRFunction*));
    Module -> FunctionNames = NewAlVector(sizeof(AliceString*));
    return Module;
}

AliceIRBuilder* NewAlIRBuilder()
{
    AliceIRBuilder* Builder = AlAllocate(sizeof(AliceIRBuilder));
    Builder -> CurrentModule = NewAlIRModule("root");
    Builder -> CurrentBlock = NULL;
    Builder -> CurrentFunction = NULL;
    return Builder;
}

AliceIRContext* NewAlIRContext()
{
    // Not relevant for now
}

AliceIRSlot* NewAlIRSlot(CString Name, AliceType* Type)
{
    AliceIRSlot* Slot = AlAllocate(sizeof(AliceIRSlot));
    Slot -> Name = AlStringFrom(Name);
    Slot -> Type = Type;
    return Slot;
}


Void NewAlIRBlockInstruction(AliceIRBlock* Block, AliceIRInstruction* Instruction)
{
    PushAlStack(Block -> Instructions, &Instruction);
}

Void NewAlIRFunctionBlock(AliceIRFunction* Function, AliceIRBlock* Block)
{
    NewElementAlDictionary(Function -> Blocks, Block -> Name, &Block);
    PushAlVector(Function -> BlockNames, &Block -> Name);
    Function -> BlockCount++;
}

Void NewAlIRModuleFunction(AliceIRModule* Module, AliceIRFunction* Function)
{
    NewElementAlDictionary(Module -> Functions, Function -> Name, &Function);
    PushAlVector(Module -> FunctionNames, &Function -> Name);
}

Usize NewSlotIRBuilder(AliceIRBuilder* Builder, MemberDeclaration* Member)
{
    AliceIRFunction* Function = Builder -> CurrentFunction;
    AliceIRSlot* Slot = NewAlIRSlot(Member -> Name -> Chars, Member -> Type);
    Usize ID = Function -> Slots -> VSize;
    PushAlVector(Function -> Slots, &Slot);
    Member -> Symbol -> Slot = ID;
    return ID;
}

Void NewAlIRInstructionIRBuilder(AliceIRBuilder* Builder, AliceIRInstruction* Instruction)
{
    AliceIRBlock* Block = Builder -> CurrentBlock;
    NewAlIRBlockInstruction(Block, Instruction);
}

Void NewAlIRBlockIRBuilder(AliceIRBuilder* Builder, AliceIRBlock* Block)
{
    AliceIRFunction* Function = Builder -> CurrentFunction;
    Builder -> CurrentBlock = Block;
    NewAlIRFunctionBlock(Function, Block);
}

Void NewAlIRFunctionIRBuilder(AliceIRBuilder* Builder, AliceIRFunction* Function)
{
    AliceIRModule* Module = Builder -> CurrentModule;
    Builder -> CurrentFunction = Function;
    NewAlIRModuleFunction(Module, Function);
}

AliceIRModule* BuildIRFromTypedASTIRBuilder(AliceIRBuilder* Builder, ParserNode* AST)
{
    BuildFromParserNodeIRBuilder(Builder, AST);
    return Builder -> CurrentModule;
}

Void BuildFromBodyIRBuilder(AliceIRBuilder* Builder, BodyDeclaration* N)
{
    AliceVector* Statements = N -> BodyStatements;
    for (Usize Interator = 0;
        Interator < Statements -> VSize;
        Interator++)
    {
        ParserNode* Limb = ((ParserNode*)GetAlVector(Statements, Interator));
        BuildFromParserNodeIRBuilder(Builder, Limb);
    }
}

Void BuildFromFunctionImplIRBuilder(AliceIRBuilder* Builder, FunctionImplDeclaration* N)
{
    AliceIRFunction* Function = NewAlIRFunction(N -> Head -> Name -> Chars, N -> Head -> ReturnType);
    AliceIRBlock* EntryBlock = NewAlIRBlock(EntryBlockMacro);

    NewAlIRFunctionIRBuilder(Builder, Function);
    NewAlIRBlockIRBuilder(Builder, EntryBlock);

    // Handling the slots
    for (Usize Interator = 0; Interator < N -> Head -> Arguments -> Members -> VSize; Interator++)
    {
        MemberDeclaration* Member = ((MemberDeclaration*)GetAlVector(N -> Head -> Arguments -> Members, Interator));
        NewSlotIRBuilder(Builder, Member);
    }
    Function -> ParamCount = N -> Head -> Arguments -> Members -> VSize;
    BuildFromBodyIRBuilder(Builder, N -> Body);
}

Void BuildFromReturnIRBuilder(AliceIRBuilder* Builder, ReturnDeclaration* N)
{
    NewAlIRInstructionIRBuilder(
        Builder, 
        NewAlInstruction(
            &ConstantPointerToAliceIROpcode_Return,
            BuildFromExpressionIRBuilder(Builder, N -> Value),
            NULL,
            NULL
        )
    );
}

static AliceIRValue* NewAlIRFunctionLoadIRBuilder(AliceIRBuilder* Builder, Usize Slot, AliceType* Type)
{
    AliceIRValue* Source = NewAlIRValue(IRValue_Slot, NULL);
    Source -> ID = Slot;
    AliceIRValue* Destiny = NewAlIRValue(IRValue_Temporary, Type);
    NewAlIRInstructionIRBuilder(
        Builder,
        NewAlInstruction(&ConstantPointerToAliceIROpcode_Load, Source, Destiny, NULL)
    );
    return Destiny;
}

static AliceIRValue* BuildFromExpressionIRBuilder(AliceIRBuilder* Builder, Expression* N)
{
    switch (N -> Type)
    {
        case LITERAL:
            switch (N -> Value.Literal -> Type)
            {
                case ALICETK_NUMBER:
                    AliceIRValue* Value  = NewAlIRValue(IRValue_Constant, N -> ResolvedType);
                    long NumericValue = StringToInt(AlStringFrom(N -> Value.Literal->Literal), 10);
                    Value -> NumType = AlNumericType_Integer;
                    Value -> IntegerValue = NumericValue;
                    return Value;
                case ALICETK_DECIMAL: // Here, change after.
                    return NewAlIRValue(IRValue_Constant, N -> ResolvedType);
                case ALICETK_IDENTIFIER:
                    return NewAlIRFunctionLoadIRBuilder(Builder, N -> Symbol -> Slot, N -> ResolvedType);
                default:
                    break;
            }
            break;
        case UNARY:
            break;
        case BINARY:
            AliceToken* Operator = N -> Value.Binary -> Operator;
            AliceIRValue* Left = BuildFromExpressionIRBuilder(Builder, N -> Value.Binary -> Left);
            AliceIRValue* Right = BuildFromExpressionIRBuilder(Builder, N -> Value.Binary -> Right);
            break;
        default:
            break;
    }
}

Void BuildFromVariableAssignIRBuilder(AliceIRBuilder* Builder, VariableAssignDeclaration* N)
{
    if (N -> Value != NULL)
    {
        return;
    }
    return;
}

Void BuildFromMemberIRBuilder(AliceIRBuilder* Builder, MemberDeclaration* N)
{

}

Void ConversionToString__IRBuilder(AliceIRBuilder* Builder)
{

}

Void BuildFromParserNodeIRBuilder(AliceIRBuilder* Builder, ParserNode* N)
{
    switch (N -> Type)
    {
        case AsBody: 
        {
            BuildFromBodyIRBuilder(Builder, &(N -> Declaration.FieldBody));
            break;
        }
        case AsFunctionImpl:
        {
            BuildFromFunctionImplIRBuilder(Builder, &(N -> Declaration.FieldFunctionImpl));
            break;
        }
        case AsReturn:
        {
            BuildFromReturnIRBuilder(Builder, &(N -> Declaration.FieldReturn));
            break;
        }
        case AsExpression:
        {
            BuildFromExpressionIRBuilder(Builder, &(N -> Declaration.FieldExpression));
            break;
        }
        case AsVariableAssign:
        {
            BuildFromVariableAssignIRBuilder(Builder, &(N -> Declaration.FieldVariableAssign));
            break;
        }
        case AsMember:
        {
            BuildFromMemberIRBuilder(Builder, &(N -> Declaration.FieldMember));
            break;
        }
    }
}

AliceInstructionType* MapTokenToInstruction(AliceToken* TokenT, AliceType* LeftType, AliceType* RightType)
{
    switch (TokenT -> Type)
    {
        case ALICETK_ASTERISK: return NewAlInstructionType(AliceIROpcode_IMultiplication);
        default:
            break;
    }
}
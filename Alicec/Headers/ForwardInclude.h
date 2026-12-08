#ifndef _FOWARD_INCLUDE_
#define _FOWARD_INCLUDE_

typedef void Void;
typedef void* VoidPointer;

typedef unsigned short int Bool;
typedef unsigned long long int Usize;
typedef long long int Dsize;
typedef uint8_t Placeholder;
typedef const char* CString;

typedef struct Struct__AliceString  AliceString;
typedef struct Struct__AliceVector  AliceVector;
typedef struct Struct__AliceStack   AliceStack;
typedef struct Struct__AliceType    AliceType;
typedef struct Struct__Expression   Expression;

typedef union Union__AliceTypeInformation AliceTypeInformation;
typedef struct Struct__AliceTypeComplexInformation AliceTypeComplexInformation;
typedef struct Struct__AliceTypeGenericInformation AliceTypeGenericInformation;
typedef struct Struct__AliceTypePointerInformation AliceTypePointerInformation;
typedef struct Struct__AliceTypeNumericInformation AliceTypeNumericInformation;

typedef struct Struct__SemanticAnalyserState SemanticAnalyserState;
typedef struct Struct__SemanticAnalysisResult SemanticAnalysisResult;
typedef struct Struct__ScopeContext ScopeContext;
typedef struct Struct__ScopeObject ScopeObject;
typedef struct Struct__LocalSymbol LocalSymbol;

typedef union Union__AliceCodeContent AliceCodeContent;
typedef struct Struct__AliceCodeContext AliceCodeContext;
typedef struct Struct__AliceCodeLine AliceCodeLine;
typedef struct Struct__AliceCodeFormat AliceCodeFormat;
typedef struct Struct__AliceCodeBlock AliceCodeBlock;
typedef struct Struct__AliceCodeWritter AliceCodeWritter;
typedef struct Struct__AliceCompilerResult AliceCompilerResult;

// Some i'll say this is a level 999 witchery and i need to be killed but you can't stop me >:)
#define Declaration(Name) typedef struct Struct__##Name##Declaration Name##Declaration;
Declaration(FunctionHead)
Declaration(Body)
Declaration(FunctionImpl)
Declaration(VariableAssign)
Declaration(Member)
Declaration(Flag)
Declaration(MethodCall)
Declaration(FunctionCall)
Declaration(CallArguments)
Declaration(MemberGroup)
Declaration(FieldAcess)
Declaration(VariableReassign)
Declaration(Return)
typedef struct Struct__ParserState ParserState;
typedef struct Struct__ParserNode ParserNode;
typedef struct Struct__ParserStateContext ParserStateContext;

typedef union Union__ParserNodeDeclaration ParserNodeDeclaration;

typedef struct Struct__AliceIRValue AliceIRValue;
typedef struct Struct__AliceInstructionType AliceInstructionType;
typedef struct Struct__AliceIRInstruction AliceIRInstruction;
typedef struct Struct__AliceIRBlock AliceIRBlock;
typedef struct Struct__AliceIRFunction AliceIRFunction;
typedef struct Struct__AliceIRModule AliceIRModule;
typedef struct Struct__AliceIRBuilder AliceIRBuilder;
typedef struct Struct__AliceIRContext AliceIRContext;
typedef struct Struct__AliceIRSlot AliceIRSlot;

typedef struct Struct__AliceCompilationAttributes AliceCompilationAttributes;
typedef struct Struct__AliceCompilationAttributesReader AliceCompilationAttributesReader; 

typedef struct Struct__AliceManagementObject AliceManagementObject;
typedef AliceCompilationAttributesReader* AliceCompilationAttributesReaderRef;
typedef AliceCompilationAttributes* AliceCompilationAttributesRef;
typedef AliceManagementObject* AliceManagementObjectRef;
typedef SemanticAnalyserState* SemanticAnalyserStateRef;
typedef SemanticAnalysisResult* SemanticAnalysisResultRef;

struct Struct__LocalSymbol
{
    AliceString* Name;
    AliceType* Type;
    Usize Slot;
};

typedef enum Enum__NumericType
{
    AlNumericType_Floating = -1,
    AlNumericType_Integer = 1
} AliceNumericType;

typedef enum Enum__AliceCastingType
{
    AlCastingType_NoCasting = -3,
    AlCastingType_Implicit = -2,
    AlCastingType_Explicit = -1, // ^ Can
    AlCastingType_Invalid = 0, //  v Can't
    AlCastingType_Unsolved = 1
} AliceCastingType;

#endif